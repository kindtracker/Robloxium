#include <stdio.h>

#include "File.h"
#include "Robloxium.h"

const char *Fopen(const char *FileName) {
  FILE *FilePtr = fopen(FileName, "r");

  fseek(FilePtr, 0, SEEK_END);
  size_t Size = ftell(FilePtr);
  fseek(FilePtr, 0, SEEK_SET);

  char *Content = Malloc(Size + 1);
  fread(Content, Size, 1, FilePtr);
  Content[Size] = '\0';

  fclose(FilePtr);

  return Content;
}
