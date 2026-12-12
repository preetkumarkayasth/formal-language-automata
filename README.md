# Formal Language & Automata

## SGA1_Hex-Lexer — Extended Lexical Analyzer
`lexer_hex.c` extends a DFA-based lexical analyzer in C so that it recognises **hexadecimal numbers** (`TOKEN_HEX`) in addition to identifiers, integers and operators. The DFA gets three new states (`ZERO_STATE`, `HEX_PREFIX_STATE`, `HEX_STATE`). `main()` runs built-in test inputs such as `id76 + 0x1F / 45` and `0x + 0xG1 + 0x1A` (valid and invalid hex).

`Graded_Assignment1_HexLexer.docx` is the written submission.

```bash
cd SGA1_Hex-Lexer
gcc -o lexer_hex lexer_hex.c
./lexer_hex
```

## SGA2_Assignment-Brief
`Staff Graded Assignment 2 formal language.pdf` is the **question paper** for Graded Assignment 2 (Context-Free Grammars, grammar simplification and the Pumping Lemma). It is only the brief — **no solution for SGA2 was present in the archive.**

## Contents
```text
03_Formal-Language-Automata/
├── SGA1_Hex-Lexer/
│   ├── Graded_Assignment1_HexLexer.docx
│   └── lexer_hex.c
└── SGA2_Assignment-Brief/
    └── Staff Graded Assignment 2 formal language.pdf
```

---
*Author: Preetkumar Kayasth · BSc Computer Science coursework*
