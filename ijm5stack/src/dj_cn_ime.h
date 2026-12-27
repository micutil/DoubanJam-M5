#ifndef __DJ_CN_IME_H__
#define __DJ_CN_IME_H__

#include <stdint.h>
#include <string.h>
#include "dj_cn_dict.h"

// Implemented in keyboard.h (pushes raw bytes into IchigoJam key buffer)
static void dj_ime_raw_push(unsigned char ch);

// IME modes:
//   0: ASCII
//   1: Chinese Pinyin
static volatile int g_dj_ime_mode = 0;
static volatile int g_dj_font_mode = 0;

#define DJ_PY_MAX_BYTES 32
static char g_dj_py[DJ_PY_MAX_BYTES + 4];
static int  g_dj_py_len = 0;
static int  g_dj_disp_chars = 0;
static int  g_dj_conv_active = 0;
static int  g_dj_conv_idx = 0;
static int  g_dj_conv_match_len = 0;

static void dj_ime_emit_utf8_str(const char* s) {
  while (*s) {
    dj_ime_raw_push((unsigned char)*s++);
  }
}

static void dj_ime_bs_n(int n) {
  for (int i = 0; i < n; i++) {
    dj_ime_raw_push(0x08);
  }
}

static int dj_count_utf8_chars(const char* s, int byte_len) {
  int cnt = 0;
  for (int i = 0; i < byte_len; i++) {
    if (((unsigned char)s[i] & 0xC0) != 0x80) cnt++;
  }
  return cnt;
}

static void dj_ime_commit(void) {
  g_dj_py_len = 0;
  g_dj_disp_chars = 0;
  g_dj_conv_active = 0;
  g_dj_conv_idx = 0;
  g_dj_conv_match_len = 0;
  g_dj_py[0] = 0;
}

static void dj_ime_reset(void) {
  dj_ime_commit();
}

static void dj_ime_set_mode(int m) {
  if (m < 0 || m > 1) m = 0;
  dj_ime_reset();
  g_dj_ime_mode = m;
}

static int dj_ime_get_mode(void) { return g_dj_ime_mode; }

static int dj_ime_toggle(void) {
  int next = (g_dj_ime_mode + 1) % 2;
  dj_ime_set_mode(next);
  return next;
}

static const char* dj_ime_short_label(void) {
  if (g_dj_ime_mode == 1) return "TAB:\xE6\x8B\xBC"; // TAB:拼
  return "TAB:OFF";
}

static void dj_ime_set_font(int f) { g_dj_font_mode = (f != 0) ? 1 : 0; }
static int dj_ime_get_font(void) { return g_dj_font_mode; }

static const dj_dict_entry_t* dj_dict_lookup(const char* py) {
  int lo = 0;
  int hi = DJ_DICT_COUNT - 1;
  while (lo <= hi) {
    int mid = (lo + hi) >> 1;
    int cmp = strcmp(kDjDict[mid].py, py);
    if (cmp == 0) return &kDjDict[mid];
    if (cmp < 0) lo = mid + 1;
    else hi = mid - 1;
  }
  return 0;
}

static int dj_dict_get_cand(const dj_dict_entry_t* e, int idx, char* out, int out_sz) {
  const char* p = e->cands;
  int cur = 0;
  int total = 1;
  for (const char* q = p; *q; q++) {
    if (*q == '|') total++;
  }
  idx = idx % total;
  while (*p && cur < idx) {
    if (*p == '|') cur++;
    p++;
  }
  int n = 0;
  while (*p && *p != '|' && n < out_sz - 1) {
    out[n++] = *p++;
  }
  out[n] = 0;
  return total;
}

static int dj_handle_space_pinyin(void) {
  if (g_dj_py_len == 0) return 0;

  if (g_dj_conv_active && g_dj_conv_match_len > 0) {
    char key[DJ_PY_MAX_BYTES + 4];
    memcpy(key, g_dj_py, g_dj_conv_match_len);
    key[g_dj_conv_match_len] = 0;
    const dj_dict_entry_t* e = dj_dict_lookup(key);
    if (!e) {
      dj_ime_commit();
      return 0;
    }
    char cand[64];
    g_dj_conv_idx++;
    dj_dict_get_cand(e, g_dj_conv_idx, cand, sizeof(cand));
    dj_ime_bs_n(g_dj_disp_chars);
    dj_ime_emit_utf8_str(cand);
    g_dj_disp_chars = dj_count_utf8_chars(cand, (int)strlen(cand));
    return 1;
  }

  // Exact match first, then longest prefix match
  const dj_dict_entry_t* e = 0;
  int mlen = g_dj_py_len;
  char key[DJ_PY_MAX_BYTES + 4];
  while (mlen > 0) {
    memcpy(key, g_dj_py, mlen);
    key[mlen] = 0;
    e = dj_dict_lookup(key);
    if (e) break;
    mlen--;
  }
  if (!e) {
    dj_ime_commit();
    return 0;
  }

  char cand[64];
  dj_dict_get_cand(e, 0, cand, sizeof(cand));
  dj_ime_bs_n(g_dj_disp_chars);
  dj_ime_emit_utf8_str(cand);

  if (mlen < g_dj_py_len) {
    // Prefix matched: keep remaining pinyin tail for next conversion
    int rem = g_dj_py_len - mlen;
    memmove(g_dj_py, g_dj_py + mlen, rem);
    g_dj_py_len = rem;
    g_dj_py[rem] = 0;
    dj_ime_emit_utf8_str(g_dj_py);
    g_dj_disp_chars = rem;
    g_dj_conv_active = 0;
    g_dj_conv_idx = 0;
    g_dj_conv_match_len = 0;
  } else {
    g_dj_disp_chars = dj_count_utf8_chars(cand, (int)strlen(cand));
    g_dj_conv_active = 1;
    g_dj_conv_idx = 0;
    g_dj_conv_match_len = mlen;
  }
  return 1;
}

static void dj_ime_feed(unsigned char ch) {
  if (ch == '\t' || ch == 0x0B) {
    dj_ime_toggle();
    return;
  }
  if (g_dj_ime_mode == 0) {
    dj_ime_raw_push(ch);
    return;
  }

  // Pass through UTF-8 multibyte sequences from Web/OS IME cleanly
  if (ch >= 0xC0) {
    dj_ime_commit();
    dj_ime_raw_push(ch);
    return;
  }
  if (ch >= 0x80) {
    dj_ime_raw_push(ch);
    return;
  }

  // Enter commits active candidate / pinyin
  if (ch == '\r' || ch == '\n') {
    dj_ime_commit();
    dj_ime_raw_push(ch);
    return;
  }

  // Backspace
  if (ch == 0x08 || ch == 0x7F) {
    if (g_dj_conv_active) {
      dj_ime_bs_n(g_dj_disp_chars);
      dj_ime_emit_utf8_str(g_dj_py);
      g_dj_conv_active = 0;
      g_dj_disp_chars = g_dj_py_len;
      return;
    }
    if (g_dj_py_len > 0) {
      g_dj_py_len--;
      g_dj_py[g_dj_py_len] = 0;
      if (g_dj_disp_chars > 0) g_dj_disp_chars--;
    }
    dj_ime_raw_push(ch);
    return;
  }

  // Space converts or cycles candidate
  if (ch == ' ' && g_dj_py_len > 0) {
    if (dj_handle_space_pinyin()) return;
    dj_ime_raw_push(' ');
    return;
  }

  // Non-alphabetic character commits and emits
  char lower = (ch >= 'A' && ch <= 'Z') ? (char)(ch - 'A' + 'a') : (char)ch;
  if (lower < 'a' || lower > 'z') {
    dj_ime_commit();
    if (ch == '.') {
      dj_ime_emit_utf8_str("\xE3\x80\x82"); // 。
    } else if (ch == ',') {
      dj_ime_emit_utf8_str("\xE3\x80\x81"); // 、
    } else {
      dj_ime_raw_push(ch);
    }
    return;
  }

  if (g_dj_conv_active) {
    dj_ime_commit();
  }

  if (g_dj_py_len < DJ_PY_MAX_BYTES) {
    g_dj_py[g_dj_py_len++] = lower;
    g_dj_py[g_dj_py_len] = 0;
    g_dj_disp_chars++;
  } else {
    dj_ime_commit();
    g_dj_py[0] = lower;
    g_dj_py[1] = 0;
    g_dj_py_len = 1;
    g_dj_disp_chars = 1;
  }
  dj_ime_raw_push((unsigned char)lower);
}

#endif // __DJ_CN_IME_H__
