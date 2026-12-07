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
        } else if (strcmp(Name, "Anchored") == 0) {
          Instance->Anchored = strcmp(Property->Value, "true") == 0;
        } else if (strcmp(Name, "CanCollide") == 0) {
          Instance->CanCollide = strcmp(Property->Value, "true") == 0;
        } else if (strcmp(Name, "BrickColor") == 0) {
          int BrickColor = EngineStringToBrickColor(Property->Value);
          Color3Type Color = EngineBrickColorToColor3(BrickColor);
          Instance->Color = Color;
        } else if (strcmp(Name, "Color") == 0) {
          Color3Type *Color = &Instance->Color;

          const char *Token = strtok(Property->Value, ", ");
          int Idx = 0;

          while (Token && Idx < 3) {
            float Value = atof(Token);

            if (Idx == 0) {
              Color->R = Value;
            } else if (Idx == 1) {
              Color->G = Value;
            } else if (Idx == 2) {
              Color->B = Value;
            }

            Idx++;
            Token = strtok(NULL, ", ");
          }
        } else if (strcmp(Name, "Shape") == 0) {
          int Shape = EngineStringToEnumItem(PartTypeEnum, PartTypeEnumCount,
                                             Property->Value);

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
