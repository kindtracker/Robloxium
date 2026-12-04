#pragma once

typedef struct XmlNode XmlNode;

struct XmlNode {
  const char *Name;
  char **Attributes;
  XmlNode **Children;
};

XmlNode *XmlParseText(const char *Text);
