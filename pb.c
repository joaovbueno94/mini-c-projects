// Copyright 2026 João Vinícius Bueno

#include <asm-generic/ioctls.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

static const char *font[][2] = {{"█▀█", "█▄█"},

                                {"▀█ ", "▄█▄"},

                                {"▀▀█", "██▄"},

                                {"▀▀█", "▄██"},

                                {"█ █", " ▀█"},

                                {"█▀▀", "▄▄█"},

                                {"█▀▀", "█▄█"},

                                {"▀▀█", " █ "},

                                {"█▀█", "███"},

                                {"█▀█", "▀▀█"},

                                {"▀▄▀", "▀ ▀"},

                                {"   ", "   "}};

typedef enum {
  NUM_0 = 0,
  NUM_1,
  NUM_2,
  NUM_3,
  NUM_4,
  NUM_5,
  NUM_6,
  NUM_7,
  NUM_8,
  NUM_9,
  NUM_PERC,
  NUM_NONE
} Number;

static atomic_bool done = false;
static _Atomic uint64_t bytes_copied = 0;

static uint64_t bytes_total = 0;

static int columns = 80;
volatile sig_atomic_t needs_resize = 0;

static const char *GREEN = "\e[32m";
static const char *DIM = "\e[2m";
static const char *RST = "\e[0m";

void handle_sigwinch(int sig) { needs_resize = 1; }

void get_window_size(void) {
  struct winsize ws;

  if (ioctl(STDERR_FILENO, TIOCGWINSZ, &ws) == -1) {
    fputs("[error] Error getting window size", stderr);
    return;
  }

  columns = ws.ws_col;
}

void print_number(int i) {
  fprintf(stderr, "%s", font[i][0]);
  fputs("\e[1B\e[3D", stderr);
  fprintf(stderr, "%s", font[i][1]);
  fputs("\e[1A\e[1C", stderr);
}

void print_percent(uint64_t pct) {
  Number hundreds = NUM_NONE, tens, ones;
  uint64_t tmp;

  if (pct < 100) {
    hundreds = NUM_NONE;
  } else {
    tmp = pct / 100;
    tmp %= 10;
    hundreds = tmp;
  }

  if (pct < 10) {
    tens = NUM_NONE;
  } else {
    tmp = pct / 10;
    tmp %= 10;
    tens = tmp;
  }

  ones = pct % 10;

  print_number(hundreds);
  print_number(tens);
  print_number(ones);
  print_number(NUM_PERC);
}

static const char *format_total(uint64_t total) {
  static char s[256];
  static const char *units[] = {"B", "KiB", "MiB", "GiB", "TiB"};

  int n_units = sizeof(units) / sizeof(units[0]);
  int unit = 0;
  double formated_total = (double)total;

  while (formated_total > 1024.0 && unit < n_units) {
    ++unit;
    formated_total /= 1024.0;
  }

  snprintf(s, sizeof(s), "%.2f %s", formated_total, units[unit]);

  return s;
}

static const char *format_speed(uint64_t speed) {
  static char s[256];
  static const char *units[] = {"B", "KiB", "MiB", "GiB", "TiB"};

  int n_units = sizeof(units) / sizeof(units[0]);
  int unit = 0;
  double formated_speed = (double)speed;

  while (formated_speed > 1024.0 && unit < n_units) {
    ++unit;
    formated_speed /= 1024.0;
  }

  snprintf(s, sizeof(s), "%.2f %s/s", formated_speed, units[unit]);

  return s;
}

static const char *format_eta(uint64_t eta) {
  static char s[256];

  uint64_t minutes = eta / 60;
  uint64_t seconds = eta % 60;

  snprintf(s, sizeof(s), "%02lu:%02lu", minutes, seconds);

  return s;
}

static void save_cursor(void) { fputs("\e7", stderr); }

static void restore_cursor(void) { fputs("\e8", stderr); }

static void *worker_thread(void *arg) {
  unsigned char buffer[BUFSIZ];

  while (true) {
    ssize_t n_read = read(STDIN_FILENO, buffer, sizeof(buffer));

    if (n_read == 0) {
      // Done reading
      break;
    } else if (n_read == -1) {
      // Error
      if (errno == EINTR) {
        continue;
      }
      fprintf(stderr, "[error] Error reading data. Error no. %d\n", errno);
      goto done;
    }

    // Write the data read
    ssize_t offset = 0;

    while (offset < n_read) {
      ssize_t n_write = write(STDOUT_FILENO, buffer + offset, n_read - offset);
      if (n_write == -1) {
        // Error
        if (errno == EINTR) {
          continue;
        }
        fprintf(stderr, "[error] Error writing data. Error no. %d\n", errno);
        goto done;
      }
      offset += n_write;
      atomic_fetch_add(&bytes_copied, (uint64_t)n_write);
      break;
    }
  }

done:
  atomic_store(&done, true);
  return NULL;
}

void draw_block_row(uint64_t pct_copied) {
  // draw the blocks
  const char *block_7_8 = "▉";
  for (int i = 0; i < columns - 2; ++i) {
    int pct = i * 100 / columns;

    if (pct < pct_copied) {
      fprintf(stderr, "%s", GREEN);
    } else {
      fprintf(stderr, "%s", DIM);
    }
    fprintf(stderr, "%s", block_7_8);
    fprintf(stderr, "%s", RST);
  }
}

static void render_progress(void) {
  static uint64_t prev_copied = 0;
  uint64_t cur_copied = atomic_load(&bytes_copied);
  uint64_t total = bytes_total;
  uint64_t eta = 0;

  uint64_t pct_copied = (cur_copied * 100) / total;

  // calculate speed
  uint64_t speed = cur_copied - prev_copied;

  // calculate eta
  if (speed != 0) {
    uint64_t bytes_left = total - cur_copied;
    eta = bytes_left / speed;
  }

  prev_copied = cur_copied;

  // Move the cursor and draw the blocks
  restore_cursor();
  fputs("\e[1B\e[1C", stderr);
  draw_block_row(pct_copied);
  restore_cursor();
  fputs("\e[2B\e[1C", stderr);
  draw_block_row(pct_copied);

  // Draw the stats
  int spaces = (columns - 3) / 4;
  restore_cursor();
  fprintf(stderr, "\e[4B\e[1C%s", GREEN);
  print_percent(pct_copied);
  fprintf(stderr, "\e[%dC%-*s", spaces - 16 - 1 + 2, spaces - 2,
          format_total(total));
  fprintf(stderr, "\e[3C%-*s", spaces - 2, format_speed(speed));
  fprintf(stderr, "\e[3C%-*s", spaces - 2, format_eta(eta));
  fprintf(stderr, "%s", RST);

  restore_cursor();
  fputs("\e[6B", stderr);
  fflush(stderr);
}

static void repeat_text(const char *s, int times) {
  for (int i = 0; i < times; ++i) {
    fprintf(stderr, "%s", s);
  }
}

static void draw_static_ui(void) {
  const char *WE = "─";
  const char *NS = "│";
  const char *SE = "┌";
  const char *NE = "└";
  const char *SW = "┐";
  const char *NW = "┘";
  // const char *SWE = "┬";
  // const char *NWE = "┴";

  restore_cursor();

  fprintf(stderr, "%s", GREEN);

  // Open the box
  fprintf(stderr, "%s", SE);
  repeat_text(WE, columns - 2);
  fprintf(stderr, "%s\n", SW);

  // Put empty room in box
  for (int i = 0; i < 2; ++i) {
    fprintf(stderr, "%s", NS);
    repeat_text(" ", columns - 2);
    fprintf(stderr, "%s\n", NS);
  }

  // Close the box
  fprintf(stderr, "%s", NE);
  repeat_text(WE, columns - 2);
  fprintf(stderr, "%s\n", NW);

  fprintf(stderr, "%s%s", RST, DIM);

  int spaces = (columns - 3) / 4;
  repeat_text(" ", spaces);
  fprintf(stderr, "%s", NS);
  repeat_text(" ", spaces);
  fprintf(stderr, "%s", NS);
  repeat_text(" ", spaces);
  fprintf(stderr, "%s", NS);
  fputs("\n", stderr);

  fprintf(stderr, "%*s", spaces, "");
  fprintf(stderr, "%s", NS);
  fprintf(stderr, "%-*s", spaces, " total");
  fprintf(stderr, "%s", NS);
  fprintf(stderr, "%-*s", spaces, " speed");
  fprintf(stderr, "%s", NS);
  fprintf(stderr, "%-*s", spaces, " eta");

  fprintf(stderr, "%s", RST);
}

void clear_screen(void) {
  restore_cursor();

  for (int i = 0; i < 6; ++i) {
    fputs("\e[2K\e[1B", stderr);
  }
  fflush(stderr);
}

int main(int argc, char *argv[]) {
  pthread_t worker;

  // Grab arguments from the user
  int opt;
  while ((opt = getopt(argc, argv, "s:")) != -1) {
    switch (opt) {
    case 's':
      // size argument
      char *end; // NOLINT
      bytes_total = strtoull(optarg, &end, 10);
      if (errno != 0 || *end != '\0') {
        fprintf(stderr, "[error] Invalid size: %s\n", optarg);
        return EXIT_FAILURE;
      }
      break;
    default:
      fputs("[error] Invalid arguments", stderr);
      return EXIT_FAILURE;
    }
  }

  // Start a new thread
  int errcode = pthread_create(&worker, NULL, worker_thread, NULL);
  if (errcode) {
    fprintf(stderr, "[error] Error creating thread. Error code no. %d\n",
            errcode);
    return EXIT_FAILURE;
  }

  if (bytes_total == 0) {
    fputs("Total size cannot be 0\n", stderr);
    return EXIT_FAILURE;
  }

  signal(SIGWINCH, handle_sigwinch);
  get_window_size();
  // Make room for display before saving cursor
  fputs("\n\n\n\n\n\n", stderr);
  fflush(stderr);
  fputs("\e[6A", stderr);
  save_cursor();

  draw_static_ui();

  // New thread is running - display the stats until the thread is done
  while (!atomic_load(&done)) {
    if (needs_resize) {
      get_window_size();
      needs_resize = 0;
      clear_screen();
      draw_static_ui();
    }
    render_progress();
    sleep(1);
  }
  render_progress();

  // Wait for the other thread to finish
  errcode = pthread_join(worker, NULL);
  if (errcode) {
    fprintf(stderr, "[error] Error joining the thread. Error code no. %d\n",
            errcode);
    return EXIT_FAILURE;
  }

  fputs("\n", stderr);

  return EXIT_SUCCESS;
}
