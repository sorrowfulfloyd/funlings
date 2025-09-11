#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// thanks to objective-c bros on stackoverflow uwu, I should probably look more
// into macros lol

#define BETWEEN(value, min, max) ((value) <= max && value >= min)

#define SHIFT 7

// we only want to process ascii chars that represent the alphabet
// see ascii table for more info
#define MIN_H 65
#define MAX_H 90
#define MIN_L 97
#define MAX_L 122

#define CC 31  // ASCII CONTROL CHARS - IGNORE 'EM

typedef struct {
  char *str;
  size_t len;
  size_t size;
} String;

String *string;

String *init() {
  string = malloc(sizeof(String));
  string->len = 0;
  string->size = 64;

  string->str = malloc(string->size * sizeof(char));

  return string;
}

void grow(String *str) {
  str->size *= 2;
  char *temp = realloc(str->str, str->size * sizeof(char));
  if (temp != NULL) {
    str->str = temp;
  } else {
    fprintf(stderr, "Out of memory\n");
    exit(1);
  }
}

void erase(String *str) {
  free(str->str);
  free(str);
}

int main(void) {
  String *i = init();

  // printf("%lu\n", strlen(i->str));
  char ch;

  while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
    if (i->len >= i->size) {
      grow(i);
    }

    i->str[i->len++] = ch;
  }

  for (size_t y = 0; y < i->len; y++) {
    if (i->str[y] <= CC) {
      i->len--;
      break;
    }

    if (i->len >= i->size) {
      grow(i);
    }

    if (BETWEEN(i->str[y], MIN_L, MAX_L) || BETWEEN(i->str[y], MIN_H, MAX_H)) {
      if (i->str[y] + SHIFT > MAX_L && BETWEEN(i->str[y], MIN_L, MAX_L))
        i->str[y] = MIN_L + (i->str[y] - MAX_L - 1);
      else if (i->str[y] + SHIFT > MAX_H && BETWEEN(i->str[y], MIN_H, MAX_H))
        i->str[y] = MIN_H + (i->str[y] - MAX_H - 1);
      // printf(" %d ", i[y]); // int representation after shifting
      i->str[y] += SHIFT;
      printf("%c", i->str[y]);
    } else {
      printf("%c", i->str[y]);
    }
  }
  // printf("\nchar len: %lu char size: %lu\n", i->len,
  //        i->size); // int representation before shifting
  //                  // printf("\n");
  //                  // erase(i);

  return 0;
}
