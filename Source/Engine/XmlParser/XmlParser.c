#include <stdlib.h>
#include <string.h>

#include "Robloxium.h"
#include "XmlParser.h"

enum {
  TokenStartTag,
  TokenEndTag,
  TokenEndStartTag,
  TokenIdent,
  TokenString,
  TokenEqual,
  TokenSlash,
  TokenText
};

typedef struct TokenType TokenType;

struct TokenType {
  int Kind;
  char *Value;
  TokenType *Next;
};

static TokenType *XmlTokenizeText(const char *Text) {
  TokenType *Head = NULL;
  TokenType *Tail = NULL;

  while (*Text) {
    if (*Text == '<') {
      int Kind = TokenStartTag;

      if (Text[1] == '/') {
        Kind = TokenEndStartTag;
        Text += 2;
      } else {
        Text++;
      }

      TokenType *Token = Malloc(sizeof(TokenType));
      Token->Kind = Kind;

      if (Tail) {
        Tail->Next = Token;
      } else {
        Head = Token;
      }

      Tail = Token;
      continue;
    }

    if (*Text == '>') {
      TokenType *Token = Malloc(sizeof(TokenType));
      Token->Kind = TokenEndTag;

      if (Tail) {
        Tail->Next = Token;
      } else {
        Head = Token;
      }

      Tail = Token;
      Text++;
      continue;
    }

    if (*Text == '=') {
      TokenType *Token = Malloc(sizeof(TokenType));
      Token->Kind = TokenEqual;

      if (Tail) {
        Tail->Next = Token;
      } else {
        Head = Token;
      }

      Tail = Token;
      Text++;
      continue;
    }

    if (*Text == '/') {
      TokenType *Token = Malloc(sizeof(TokenType));
      Token->Kind = TokenSlash;

      if (Tail) {
        Tail->Next = Token;
      } else {
        Head = Token;
      }

      Tail = Token;
      Text++;
      continue;
    }

    if (*Text == '"' || *Text == '\'') {
      char Quote = *Text++;
      const char *Start = Text;

      while (*Text && *Text != Quote) {
        Text++;
      }

      if (!*Text) {
        return NULL;
      }

      size_t Length = Text - Start;

      TokenType *Token = Malloc(sizeof(TokenType));
      Token->Kind = TokenString;
      Token->Value = Malloc(Length + 1);

      memcpy(Token->Value, Start, Length);
      Token->Value[Length] = '\0';

      if (Tail) {
        Tail->Next = Token;
      } else {
        Head = Token;
      }

      Tail = Token;
      Text++;
      continue;
    }

    if (*Text == ' ' || *Text == '\n' || *Text == '\t' || *Text == '\r') {
      Text++;
      continue;
    }

    const char *Start = Text;

    int IsText = Tail && Tail->Kind == TokenEndTag;

    while (*Text && *Text != '<' &&
           (IsText || (*Text != ' ' && *Text != '\n' && *Text != '\t' &&
                       *Text != '\r')) &&
           *Text != '>' && *Text != '=' && *Text != '/' && *Text != '"' &&
           *Text != '\'') {
      Text++;
    }

    size_t Length = Text - Start;

    TokenType *Token = Malloc(sizeof(TokenType));
    Token->Kind = TokenIdent;
    Token->Value = Malloc(Length + 1);

    memcpy(Token->Value, Start, Length);
    Token->Value[Length] = '\0';

    if (Tail) {
      Tail->Next = Token;
    } else {
      Head = Token;
    }

    Tail = Token;
  }

  return Head;
}

static void XmlFreeTokens(TokenType *Token) {
  while (Token) {
    TokenType *Next = Token->Next;

    free(Token->Value);
    free(Token);

    Token = Next;
  }
}

int XmlParseElement(TokenType **Token, XmlNode *Node) {
  if (!*Token || (*Token)->Kind != TokenStartTag) {
    return RobloxiumFail;
  }

  *Token = (*Token)->Next;

  if (!*Token || (*Token)->Kind != TokenIdent) {
    return RobloxiumFail;
  }

  Node->Name = StrDup((*Token)->Value);
  *Token = (*Token)->Next;

  XmlAttribute *AttributeTail = NULL;

  while (*Token && (*Token)->Kind != TokenEndTag &&
         (*Token)->Kind != TokenSlash) {
    if ((*Token)->Kind != TokenIdent) {
      return RobloxiumFail;
    }

    XmlAttribute *Attribute = Malloc(sizeof(XmlAttribute));
    Attribute->Name = StrDup((*Token)->Value);

    *Token = (*Token)->Next;

    if (!*Token || (*Token)->Kind != TokenEqual) {
      return RobloxiumFail;
    }

    *Token = (*Token)->Next;

    if (!*Token || (*Token)->Kind != TokenString) {
      return RobloxiumFail;
    }

    Attribute->Value = StrDup((*Token)->Value);

    if (Node->Attributes) {
      AttributeTail->Next = Attribute;
    } else {
      Node->Attributes = Attribute;
    }

    AttributeTail = Attribute;

    *Token = (*Token)->Next;
  }

  if (!*Token) {
    return RobloxiumFail;
  }

  if ((*Token)->Kind == TokenSlash) {
    *Token = (*Token)->Next;

    if (!*Token || (*Token)->Kind != TokenEndTag) {
      return RobloxiumFail;
    }

    *Token = (*Token)->Next;
    return RobloxiumOk;
  }

  *Token = (*Token)->Next;

  XmlNode *ChildTail = NULL;

  while (*Token) {
    if ((*Token)->Kind == TokenEndStartTag) {
      *Token = (*Token)->Next;

      if (!*Token || (*Token)->Kind != TokenIdent ||
          strcmp((*Token)->Value, Node->Name) != 0) {
        return RobloxiumFail;
      }

      *Token = (*Token)->Next;

      if (!*Token || (*Token)->Kind != TokenEndTag) {
        return RobloxiumFail;
      }

      *Token = (*Token)->Next;
      return RobloxiumOk;
    }

    if ((*Token)->Kind == TokenStartTag) {
      XmlNode *Child = Malloc(sizeof(XmlNode));

      if (XmlParseElement(Token, Child) != RobloxiumOk) {
        return RobloxiumFail;
      }

      if (Node->Children) {
        ChildTail->Next = Child;
      } else {
        Node->Children = Child;
      }

      ChildTail = Child;
      continue;
    }

    if ((*Token)->Kind == TokenIdent) {
      Node->Value = StrDup((*Token)->Value);
      *Token = (*Token)->Next;
      continue;
    }

    return RobloxiumFail;
  }

  return RobloxiumFail;
}

XmlNode *XmlParseText(const char *Text) {
  TokenType *Tokens = XmlTokenizeText(Text);
  TokenType *Token = Tokens;

  if (!Tokens) {
    return NULL;
  }

  XmlNode *Node = Malloc(sizeof(XmlNode));

  if (XmlParseElement(&Token, Node) != RobloxiumOk) {
    free(Node);
    XmlFreeTokens(Tokens);
    return NULL;
  }

  XmlFreeTokens(Tokens);

  return Node;
}

int XmlDestroyNode(XmlNode *Node) {
  if (!Node) {
    return RobloxiumOk;
  }

  XmlNode *Child = Node->Children;

  while (Child) {
    XmlNode *Next = Child->Next;
    XmlDestroyNode(Child);
    Child = Next;
  }

  XmlAttribute *Attribute = Node->Attributes;

  while (Attribute) {
    XmlAttribute *Next = Attribute->Next;

    free(Attribute->Name);
    free(Attribute->Value);
    free(Attribute);

    Attribute = Next;
  }

  free(Node->Name);
  free(Node->Value);
  free(Node);

  return RobloxiumOk;
}
