#include "BrickColor.h"
#include "Instance.h"
#include "Robloxium.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
  int Number;
  const char *Name;
  uint8_t R, G, B;
} BrickColorType;

static const BrickColorType BrickColors[] = {
    {1, "White", 242, 243, 243},
    {2, "Grey", 161, 165, 162},
    {3, "Light yellow", 249, 233, 153},
    {5, "Brick yellow", 215, 197, 154},
    {6, "Light green (Mint)", 194, 218, 184},
    {9, "Light reddish violet", 232, 186, 200},
    {11, "Pastel Blue", 128, 187, 219},
    {12, "Light orange brown", 203, 132, 66},
    {18, "Nougat", 204, 142, 105},
    {21, "Bright red", 196, 40, 28},
    {22, "Med. reddish violet", 196, 112, 160},
    {23, "Bright blue", 13, 105, 172},
    {24, "Bright yellow", 245, 205, 48},
    {25, "Earth orange", 98, 71, 50},
    {26, "Black", 27, 42, 53},
    {27, "Dark grey", 109, 110, 108},
    {28, "Dark green", 40, 127, 71},
    {29, "Medium green", 161, 196, 140},
    {36, "Light yellowish orange", 243, 207, 155},
    {37, "Bright green", 75, 151, 75},
    {38, "Dark orange", 160, 95, 53},
    {39, "Light bluish violet", 193, 202, 222},
    {40, "Transparent", 236, 236, 236},
    {41, "Tr. Red", 205, 84, 75},
    {42, "Tr. Lg blue", 193, 223, 240},
    {43, "Tr. Blue", 123, 182, 232},
    {44, "Tr. Yellow", 247, 241, 141},
    {45, "Light blue", 180, 210, 228},
    {47, "Tr. Flu. Reddish orange", 217, 133, 108},
    {48, "Tr. Green", 132, 182, 141},
    {49, "Tr. Flu. Green", 248, 241, 132},
    {50, "Phosph. White", 236, 232, 222},

    {100, "Light red", 238, 196, 182},
    {101, "Medium red", 218, 134, 122},
    {102, "Medium blue", 110, 153, 202},
    {103, "Light grey", 199, 193, 183},
    {104, "Bright violet", 107, 50, 124},
    {105, "Br. yellowish orange", 226, 155, 64},
    {106, "Bright orange", 218, 133, 65},
    {125, "Light orange", 234, 184, 146},
    {126, "Tr. Bright bluish violet", 165, 165, 203},
    {127, "Gold", 220, 188, 129},
    {128, "Dark nougat", 174, 122, 89},
    {131, "Silver", 156, 163, 168},
    {133, "Neon orange", 213, 115, 61},
    {134, "Neon green", 216, 221, 86},
    {135, "Sand blue", 116, 134, 157},
    {136, "Sand violet", 135, 124, 144},
    {137, "Medium orange", 224, 152, 100},
    {138, "Sand yellow", 149, 138, 115},
    {140, "Earth blue", 32, 58, 86},
    {141, "Earth green", 39, 70, 45},
    {143, "Tr. Flu. Blue", 207, 226, 247},
    {145, "Sand blue metallic", 121, 136, 161},
    {146, "Sand violet metallic", 149, 142, 163},
    {147, "Sand yellow metallic", 147, 135, 103},
    {148, "Dark grey metallic", 87, 88, 87},
    {149, "Black metallic", 22, 29, 50},
    {150, "Light grey metallic", 171, 173, 172},
    {151, "Sand green", 120, 144, 130},
    {153, "Sand red", 149, 121, 119},
    {154, "Dark red", 123, 46, 47},
    {157, "Tr. Flu. Yellow", 255, 246, 123},
    {158, "Tr. Flu. Red", 225, 164, 194},
    {168, "Gun metallic", 117, 108, 98},
    {176, "Red flip/flop", 151, 105, 91},
    {178, "Yellow flip/flop", 180, 132, 85},

    {194, "Medium stone grey", 163, 162, 165},

    {210, "Faded green", 112, 149, 120},
    {211, "Turquoise", 121, 181, 181},
    {212, "Light Royal blue", 159, 195, 233},
    {213, "Medium Royal blue", 108, 129, 183},
    {216, "Rust", 144, 76, 42},
    {217, "Brown", 124, 92, 70},
    {218, "Reddish lilac", 150, 112, 159},
    {219, "Lilac", 107, 98, 155},
    {220, "Light lilac", 167, 169, 206},
    {221, "Bright purple", 205, 98, 152},
    {222, "Light purple", 228, 173, 200},
    {223, "Light pink", 220, 144, 149},
    {224, "Light brick yellow", 240, 213, 160},
    {225, "Warm yellowish orange", 235, 184, 127},
    {226, "Cool yellow", 253, 234, 141},
    {232, "Dove blue", 125, 187, 221},

    {268, "Medium lilac", 52, 43, 117},
    {301, "Slime green", 80, 109, 84},
    {302, "Smoky grey", 91, 93, 105},
    {303, "Dark blue", 0, 16, 176},
    {304, "Parsley green", 44, 101, 29},
    {305, "Steel blue", 82, 124, 174},
    {306, "Storm blue", 51, 88, 130},
    {307, "Lapis", 16, 42, 220},
    {308, "Dark indigo", 61, 21, 133},
    {309, "Sea green", 52, 142, 64},
    {310, "Shamrock", 91, 154, 76},
    {311, "Fossil", 159, 161, 172},
    {327, "Crimson", 151, 0, 0},
    {328, "Mint", 177, 229, 166},
    {329, "Baby blue", 152, 194, 219},
    {330, "Carnation pink", 255, 152, 220},
    {331, "Persimmon", 255, 89, 89},
    {332, "Maroon", 117, 0, 0},
    {333, "Gold", 239, 184, 56},
    {334, "Daisy orange", 248, 217, 109},
    {335, "Pearl", 231, 231, 236},
    {336, "Fog", 199, 212, 228},
    {337, "Salmon", 255, 148, 148},
    {338, "Terra Cotta", 190, 104, 98},
    {339, "Cocoa", 86, 36, 36},
    {340, "Wheat", 241, 231, 199},

    {1004, "Really red", 255, 0, 0},
    {1005, "Deep orange", 255, 176, 0},
    {1006, "Alder", 180, 128, 255},
    {1007, "Dusty Rose", 163, 75, 75},
    {1008, "Olive", 193, 190, 66},
    {1009, "New Yeller", 255, 255, 0},
    {1010, "Really blue", 0, 0, 255},
    {1011, "Navy blue", 0, 32, 96},
    {1012, "Deep blue", 33, 84, 185},
    {1013, "Cyan", 4, 175, 236},
    {1014, "CGA brown", 170, 85, 0},
    {1015, "Magenta", 170, 0, 170},
    {1016, "Pink", 255, 102, 204},
    {1017, "Deep orange", 255, 175, 0},
};

Color3Type EngineBrickColorToColor3(int Number) {
  Color3Type Color;
  memset(&Color, 0, sizeof(Color3Type));

  for (size_t Index = 0; Index < sizeof(BrickColors) / sizeof(BrickColors[0]);
       Index++) {

    if (BrickColors[Index].Number == Number) {
      Color.R = BrickColors[Index].R / 255.0f;
      Color.G = BrickColors[Index].G / 255.0f;
      Color.B = BrickColors[Index].B / 255.0f;

      return Color;
    }
  }

  LogWarn("Invalid BrickColor Id: %d", Number);

  return Color;
}

int EngineGetClosestBrickColor(Color3Type *Color) {
  int ClosestNumber = 0;
  float ClosestDistance = INFINITY;

  for (size_t Index = 0; Index < sizeof(BrickColors) / sizeof(BrickColors[0]);
       Index++) {

    float R = BrickColors[Index].R / 255.0f;
    float G = BrickColors[Index].G / 255.0f;
    float B = BrickColors[Index].B / 255.0f;

    float Distance = (Color->R - R) * (Color->R - R) +
                     (Color->G - G) * (Color->G - G) +
                     (Color->B - B) * (Color->B - B);

    if (Distance < ClosestDistance) {
      ClosestDistance = Distance;
      ClosestNumber = BrickColors[Index].Number;
    }
  }

  return ClosestNumber;
}

const char *EngineBrickColorToString(int Number) {
  for (size_t Index = 0; Index < sizeof(BrickColors) / sizeof(BrickColors[0]);
       Index++) {

    if (BrickColors[Index].Number == Number) {
      return StrDup(BrickColors[Index].Name);
    }
  }

  LogWarn("Invalid Enum.BrickColor Id: %d", Number);

  return "Medium stone grey";
}

int EngineStringToBrickColor(const char *Name) {
  for (size_t Index = 0; Index < sizeof(BrickColors) / sizeof(BrickColors[0]);
       Index++) {

    if (strcasecmp(BrickColors[Index].Name, Name) == 0) {
      return BrickColors[Index].Number;
    }
  }

  LogWarn("Invalid Enum.BrickColor: '%s'", Name);

  return BrickColorMediumStoneGrey;
}
