#include "Instance.h"
#include "Robloxium.h"
#include <stdint.h>
#include <stdlib.h>

typedef struct {
  uint32_t Number;
  uint8_t R, G, B;
} BrickColorType;

static const BrickColorType BrickColors[] = {
    {1, 242, 243, 243},  // White
    {2, 161, 165, 162},  // Grey
    {3, 249, 233, 153},  // Light yellow
    {5, 215, 197, 154},  // Brick yellow
    {6, 194, 218, 184},  // Light green (Mint)
    {9, 232, 186, 200},  // Light reddish violet
    {11, 128, 187, 219}, // Pastel Blue
    {12, 203, 132, 66},  // Light orange brown
    {18, 204, 142, 105}, // Nougat
    {21, 196, 40, 28},   // Bright red
    {22, 196, 112, 160}, // Med. reddish violet
    {23, 13, 105, 172},  // Bright blue
    {24, 245, 205, 48},  // Bright yellow
    {25, 98, 71, 50},    // Earth orange
    {26, 27, 42, 53},    // Black
    {27, 109, 110, 108}, // Dark grey
    {28, 40, 127, 71},   // Dark green
    {29, 161, 196, 140}, // Medium green
    {36, 243, 207, 155}, // Light yellowish orange
    {37, 75, 151, 75},   // Bright green
    {38, 160, 95, 53},   // Dark orange
    {39, 193, 202, 222}, // Light bluish violet
    {40, 236, 236, 236}, // Transparent
    {41, 205, 84, 75},   // Tr. Red
    {42, 193, 223, 240}, // Tr. Lg blue
    {43, 123, 182, 232}, // Tr. Blue
    {44, 247, 241, 141}, // Tr. Yellow
    {45, 180, 210, 228}, // Light blue
    {47, 217, 133, 108}, // Tr. Flu. Reddish orange
    {48, 132, 182, 141}, // Tr. Green
    {49, 248, 241, 132}, // Tr. Flu. Green
    {50, 236, 232, 222}, // Phosph. White

    {100, 238, 196, 182}, // Light red
    {101, 218, 134, 122}, // Medium red
    {102, 110, 153, 202}, // Medium blue
    {103, 199, 193, 183}, // Light grey
    {104, 107, 50, 124},  // Bright violet
    {105, 226, 155, 64},  // Br. yellowish orange
    {106, 218, 133, 65},  // Bright orange
    {125, 234, 184, 146}, // Light orange
    {126, 165, 165, 203}, // Tr. Bright bluish violet
    {127, 220, 188, 129}, // Gold
    {128, 174, 122, 89},  // Dark nougat
    {131, 156, 163, 168}, // Silver
    {133, 213, 115, 61},  // Neon orange
    {134, 216, 221, 86},  // Neon green
    {135, 116, 134, 157}, // Sand blue
    {136, 135, 124, 144}, // Sand violet
    {137, 224, 152, 100}, // Medium orange
    {138, 149, 138, 115}, // Sand yellow
    {140, 32, 58, 86},    // Earth blue
    {141, 39, 70, 45},    // Earth green
    {143, 207, 226, 247}, // Tr. Flu. Blue
    {145, 121, 136, 161}, // Sand blue metallic
    {146, 149, 142, 163}, // Sand violet metallic
    {147, 147, 135, 103}, // Sand yellow metallic
    {148, 87, 88, 87},    // Dark grey metallic
    {149, 22, 29, 50},    // Black metallic
    {150, 171, 173, 172}, // Light grey metallic
    {151, 120, 144, 130}, // Sand green
    {153, 149, 121, 119}, // Sand red
    {154, 123, 46, 47},   // Dark red
    {157, 255, 246, 123}, // Tr. Flu. Yellow
    {158, 225, 164, 194}, // Tr. Flu. Red
    {168, 117, 108, 98},  // Gun metallic
    {176, 151, 105, 91},  // Red flip/flop
    {178, 180, 132, 85},  // Yellow flip/flop

    {194, 163, 162, 165}, // Medium stone grey

    {210, 112, 149, 120}, // Faded green
    {211, 121, 181, 181}, // Turquoise
    {212, 159, 195, 233}, // Light Royal blue
    {213, 108, 129, 183}, // Medium Royal blue
    {216, 144, 76, 42},   // Rust
    {217, 124, 92, 70},   // Brown
    {218, 150, 112, 159}, // Reddish lilac
    {219, 107, 98, 155},  // Lilac
    {220, 167, 169, 206}, // Light lilac
    {221, 205, 98, 152},  // Bright purple
    {222, 228, 173, 200}, // Light purple
    {223, 220, 144, 149}, // Light pink
    {224, 240, 213, 160}, // Light brick yellow
    {225, 235, 184, 127}, // Warm yellowish orange
    {226, 253, 234, 141}, // Cool yellow
    {232, 125, 187, 221}, // Dove blue

    {268, 52, 43, 117},   // Medium lilac
    {301, 80, 109, 84},   // Slime green
    {302, 91, 93, 105},   // Smoky grey
    {303, 0, 16, 176},    // Dark blue
    {304, 44, 101, 29},   // Parsley green
    {305, 82, 124, 174},  // Steel blue
    {306, 51, 88, 130},   // Storm blue
    {307, 16, 42, 220},   // Lapis
    {308, 61, 21, 133},   // Dark indigo
    {309, 52, 142, 64},   // Sea green
    {310, 91, 154, 76},   // Shamrock
    {311, 159, 161, 172}, // Fossil
    {327, 151, 0, 0},     // Crimson
    {328, 177, 229, 166}, // Mint
    {329, 152, 194, 219}, // Baby blue
    {330, 255, 152, 220}, // Carnation pink
    {331, 255, 89, 89},   // Persimmon
    {332, 117, 0, 0},     // Maroon
    {333, 239, 184, 56},  // Gold
    {334, 248, 217, 109}, // Daisy orange
    {335, 231, 231, 236}, // Pearl
    {336, 199, 212, 228}, // Fog
    {337, 255, 148, 148}, // Salmon
    {338, 190, 104, 98},  // Terra Cotta
    {339, 86, 36, 36},    // Cocoa
    {340, 241, 231, 199}, // Wheat

    {1004, 255, 0, 0},     // Really red
    {1005, 255, 176, 0},   // Deep orange
    {1006, 180, 128, 255}, // Alder
    {1007, 163, 75, 75},   // Dusty Rose
    {1008, 193, 190, 66},  // Olive
    {1009, 255, 255, 0},   // New Yeller
    {1010, 0, 0, 255},     // Really blue
    {1011, 0, 32, 96},     // Navy blue
    {1012, 33, 84, 185},   // Deep blue
    {1013, 4, 175, 236},   // Cyan
    {1014, 170, 85, 0},    // CGA brown
    {1015, 170, 0, 170},   // Magenta
    {1016, 255, 102, 204}, // Pink
    {1017, 255, 175, 0},   // Deep orange
};

Color3Type *EngineBrickColorToColor3(uint32_t Number) {
  Color3Type *Color = Malloc(sizeof(Color3Type));

  for (size_t Index = 0; Index < sizeof(BrickColors) / sizeof(BrickColors[0]);
       Index++) {

    if (BrickColors[Index].Number == Number) {
      Color->R = BrickColors[Index].R / 255.0f;
      Color->G = BrickColors[Index].G / 255.0f;
      Color->B = BrickColors[Index].B / 255.0f;

      return Color;
    }
  }

  return Color;
}
