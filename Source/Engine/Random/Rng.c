#include <stdint.h>

uint64_t RandomNumber = 0;

uint64_t Rng64(void) {
  const uint64_t Constant = 0x9FB21C651E98DF25;

  RandomNumber ^= ((RandomNumber << 49) | (RandomNumber >> 15)) ^
                  ((RandomNumber << 24) | (RandomNumber >> 40));
  RandomNumber *= Constant;
  RandomNumber ^= RandomNumber >> 35;
  RandomNumber *= Constant;
  RandomNumber ^= RandomNumber >> 28;

  return RandomNumber;
}
