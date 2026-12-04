#include <stdlib.h>
#include <string.h>

#include "XmlParser.h"

enum {
  TokenStartTag,
  TokenEndTag,
  TokenEndStartTag,
  TokenIdent,
  TokenString,
  TokenEqual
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

      TokenType *Token = calloc(1, sizeof(TokenType));
      Token->Kind = Kind;

      if (Tail)
        Tail->Next = Token;
      else
        Head = Token;

      Tail = Token;
      continue;
    }

    if (*Text == '>') {
      TokenType *Token = calloc(1, sizeof(TokenType));
      Token->Kind = TokenEndTag;

      if (Tail)
        Tail->Next = Token;
      else
        Head = Token;

      Tail = Token;
      Text++;
      continue;
    }

    if (*Text == '=') {
      TokenType *Token = calloc(1, sizeof(TokenType));
      Token->Kind = TokenEqual;

      if (Tail)
        Tail->Next = Token;
      else
        Head = Token;

      Tail = Token;
      Text++;
      continue;
    }

    if (*Text == '"' || *Text == '\'') {
      char Quote = *Text++;
      const char *Start = Text;

      while (*Text && *Text != Quote)
        Text++;

      size_t Length = Text - Start;

      TokenType *Token = calloc(1, sizeof(TokenType));
      Token->Kind = TokenString;
      Token->Value = malloc(Length + 1);

      memcpy(Token->Value, Start, Length);
      Token->Value[Length] = '\0';

      if (Tail)
        Tail->Next = Token;
      else
        Head = Token;

      Tail = Token;

      if (*Text)
        Text++;

      continue;
    }

    if (*Text == ' ' || *Text == '\n' || *Text == '\t' || *Text == '\r') {
      Text++;
      continue;
    }

    const char *Start = Text;

    while (*Text && *Text != '<' && *Text != '>' && *Text != '=' &&
           *Text != '"' && *Text != '\'' && *Text != ' ' && *Text != '\n' &&
           *Text != '\t' && *Text != '\r')
      Text++;

    size_t Length = Text - Start;

    TokenType *Token = calloc(1, sizeof(TokenType));
    Token->Kind = TokenIdent;
    Token->Value = malloc(Length + 1);

    memcpy(Token->Value, Start, Length);
    Token->Value[Length] = '\0';

    if (Tail)
      Tail->Next = Token;
    else
      Head = Token;

    Tail = Token;
  }

  return Head;
}

XmlNode *XmlParseText(const char *Text) {
  TokenType *Tokens = XmlTokenizeText(Text);

  return NULL;
}
