#pragma once

typedef struct XmlAttribute XmlAttribute;
typedef struct XmlNode XmlNode;

struct XmlAttribute {
  // Ownership: XmlParser
  const char *Name;
  const char *Value;
  XmlAttribute *Next;
};

struct XmlNode {
  // Ownership: XmlParser
  const char *Name;
  const char *Value;
  XmlAttribute *Attributes;
  XmlNode *Children;
  XmlNode *Next;
};

XmlNode *XmlParseText(const char *Text);
int XmlDestroyNode(XmlNode *Node);
