#include <float.h>
#include <stdint.h>

#define UART0 ((volatile uint32_t *)0x09000000)

void putc(const char c) { *UART0 = (uint32_t)c; }

void puts(const char *s) {
  while (*s)
    putc(*s++);
}

void putu(uint64_t n) {
  char buf[20];

  if (n == 0) {
    putc('0');
    return;
  }

  int i = 0;
  while (n) {
    buf[i++] = n % 10 + '0';
    n /= 10;
  }

  while (i--)
    putc(buf[i]);
}

void puti(const int64_t n) {
  uint64_t u = n;

  if (n < 0) {
    putc('-');
    u = ~u + 1;
  }

  putu(u);
}

void putd(double n, const int precision) {
  if (n < 0) {
    putc('-');
    n = -n;
  }

  // ReSharper disable once CppIdenticalOperandsInBinaryExpression
  if (n != n) {
    puts("NaN");
    return;
  }
  if (n > DBL_MAX) {
    puts("Inf");
    return;
  }

  double rounding = 0.5;
  for (int i = 0; i < precision; i++)
    rounding /= 10.0;

  n += rounding;

  const uint64_t int_part = (uint64_t)n;
  putu(int_part);

  if (precision > 0) {
    putc('.');

    double frac = n - (double)int_part;
    for (int i = 0; i < precision; i++) {
      frac *= 10.0;
      const int digit = (int)frac;
      putc('0' + digit);
      frac -= digit;
    }
  }
}

int main() {
  puts("Hello from bare metal!\n");

  putu(0);
  putc('\n');

  puti(INT64_MIN);
  putc('\n');

  puti(INT64_MAX);
  putc('\n');

  putd(2.503 * 2, 2);
  putc('\n');

  // ReSharper disable once CppIdenticalOperandsInBinaryExpression
  putd(0.0 / 0.0, 0);
  putc('\n');
  putd(-1.0 / 0.0, 0);
  putc('\n');

  return 0;
}
