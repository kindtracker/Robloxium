#include "BrickColor.h"
#include "Engine.h"
#include "Instance.h"
#include "PartType.h"
#include "Robloxium.h"
#include "XmlParser.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static InstanceType *EngineConvertInstanceXml(XmlNode *Xml) {
  InstanceType *Instance = EngineCreateInstance(Xml->Name, NULL);

  const char *Id = NULL;

  for (XmlAttribute *Attribute = Xml->Attributes; Attribute;
       Attribute = Attribute->Next) {
    if (strcmp(Attribute->Name, "Id") == 0) {
      Id = Attribute->Value;
      break;
    }
  }

  if (Id) {
    Instance->UniqueId = strtoull(Id, NULL, 10);
  }

  InstanceType **NextChild = &Instance->Children;

  for (XmlNode *Child = Xml->Children; Child; Child = Child->Next) {
    if (strcmp(Child->Name, "Properties") == 0) {
      for (XmlNode *Property = Child->Children; Property;
           Property = Property->Next) {
        const char *Name = NULL;

        for (XmlAttribute *Attribute = Property->Attributes; Attribute;
             Attribute = Attribute->Next) {
          if (strcmp(Attribute->Name, "Name") == 0) {
            Name = Attribute->Value;
            break;
          }
        }

        if (!Name) {
          continue;
        }

        if (strcmp(Name, "Name") == 0 &&
            strcmp(Property->Name, "string") == 0) {
          free(Instance->Name);
          Instance->Name = StrDup(Property->Value);
        } else if (strcmp(Name, "Position") == 0 || strcmp(Name, "Size") == 0) {
          Vector3Type Vector;
          memset(&Vector, 0, sizeof(Vector3Type));

          for (XmlNode *Axis = Property->Children; Axis; Axis = Axis->Next) {
            float Value = Axis->Value ? strtof(Axis->Value, NULL) : 0.0f;

            if (strcmp(Axis->Name, "X") == 0) {
              Vector.X = Value;
            } else if (strcmp(Axis->Name, "Y") == 0) {
              Vector.Y = Value;
            } else if (strcmp(Axis->Name, "Z") == 0) {
              Vector.Z = Value;
            }
          }

          if (strcmp(Name, "Position") == 0) {
            Instance->Position = Vector;
          } else {
            Instance->Size = Vector;
          }
        } else if (strcmp(Name, "Anchored") == 0 ||
                   strcmp(Name, "CanCollide") == 0) {
          bool Value = strcmp(Property->Value, "true") == 0;

          if (Value == false && strcmp(Property->Value, "false") != 0) {
            LogWarn("Invalid boolean value '%s' in property '%s'",
                    Property->Value, Property->Name);
            Value = true;
          }

          if (strcmp(Name, "Anchored") == 0) {
            Instance->Anchored = Value;
          } else {
            Instance->CanCollide = Value;
          }
        } else if (strcmp(Name, "BrickColor") == 0) {
          int BrickColor = EngineStringToBrickColor(Property->Value);
          Color3Type Color = EngineBrickColorToColor3(BrickColor);

          Instance->Color = Color;
        } else if (strcmp(Name, "Color") == 0) {
          Color3Type *Color = &Instance->Color;

          char *Value = strdup(Property->Value);
          const char *Token = strtok(Value, ", ");
          float Components[3];
          int Idx = 0;

          while (Token && Idx < 3) {
            char *End;
            Components[Idx] = strtof(Token, &End);

            if (*End != '\0') {
              LogWarn("Invalid Color component in property '%s': '%s'",
                      Property->Name, Token);
              break;
            }

            Idx++;
            Token = strtok(NULL, ", ");
          }

          if (Idx == 3 && !Token) {
            Color->R = Components[0];
            Color->G = Components[1];
            Color->B = Components[2];
          } else {
            LogWarn("Invalid Color value in property '%s': '%s'",
                    Property->Name, Property->Value);
          }

          free(Value);
        } else if (strcmp(Name, "Shape") == 0) {
          int Shape = EngineStringToEnumItem(
              PartTypeEnum, "PartType", PartTypeEnumCount, Property->Value);

          Instance->Shape = Shape;
        }
      }
    } else {
      *NextChild = EngineConvertInstanceXml(Child);
      NextChild = &(*NextChild)->Next;
    }
  }

  return Instance;
}

InstanceType *EngineProjectParse(const char *ProjectText) {
  XmlNode *ProjectXml = XmlParseText(ProjectText);

  InstanceType *RobloxiumInstance = Malloc(sizeof(InstanceType));
  RobloxiumInstance->ClassName = StrDup(ProjectXml->Name);

  InstanceType **NextService = &RobloxiumInstance->Children;

  for (XmlNode *Service = ProjectXml->Children; Service;
       Service = Service->Next) {
    *NextService = EngineConvertInstanceXml(Service);
    NextService = &(*NextService)->Next;
  }

  XmlDestroyNode(ProjectXml);

  return RobloxiumInstance;
}
