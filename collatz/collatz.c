// https://en.wikipedia.org/wiki/Collatz_conjecture
#include <stdio.h>
unsigned long long num = 1;
short steps = 0;

int main(void) {
  printf("Enter a number:\n");

  if (scanf("%llu", &num) != 1) {
    printf("thats no number son\n");
    return 1337;
  }

  while (num > 1) {
    if (num % 2 == 0)
      num = num / 2;
    else
      num = (num * 3) + 1;

    printf("new number: %llu\n", num);
    steps++;
  }

  printf("GOT 'EM!, in %i steps\n", steps);
  return 0;
}
