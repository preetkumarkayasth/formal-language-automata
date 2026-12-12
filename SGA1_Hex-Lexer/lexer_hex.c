/*
 * =============================================================
 * Extended Lexical Analyzer - Hexadecimal Number Recognition
 * =============================================================
 * Assignment: Graded Assignment 1 - Extending the Lexical Analyzer
 * Description: This lexer extends the base analyzer to recognize
 *              hexadecimal numbers (TOKEN_HEX) in addition to
 *              identifiers, integers, and operators.
 *
 * New Token Type Added: TOKEN_HEX
 * DFA Modifications:
 *   - Added ZERO_STATE      : entered when '0' is seen at start
 *   - Added HEX_PREFIX_STATE: entered when 'x'/'X' follows '0'
 *   - Added HEX_STATE       : accepting state for valid hex numbers
 * =============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* -------------------------------------------------------
 * TOKEN TYPE DEFINITIONS
 * TOKEN_HEX is the newly added token type for this assignment
 * ------------------------------------------------------- */
typedef enum {
    TOKEN_IDENTIFIER,   /* e.g., id76, count, x        */
    TOKEN_INTEGER,      /* e.g., 45, 100, 25            */
    TOKEN_HEX,          /* NEW: e.g., 0x1F, 0xAB, 0xFF */
    TOKEN_OPERATOR,     /* e.g., +, -, *, /, =          */
    TOKEN_LEXICAL_ERROR /* Invalid token                 */
} TokenType;

/* -------------------------------------------------------
 * DFA STATE DEFINITIONS
 * Extended to include states for hexadecimal recognition
 * ------------------------------------------------------- */
typedef enum {
    START,          /* Initial state                                  */
    ID_STATE,       /* Building an identifier                         */
    INT_STATE,      /* Building an integer                            */
    ZERO_STATE,     /* Seen leading '0' - might be hex prefix         */
    HEX_PREFIX_STATE, /* Seen '0x' or '0X' - expecting hex digits     */
    HEX_STATE,      /* ACCEPTING: valid hex digit(s) after 0x         */
    OP_STATE,       /* Operator recognized                            */
    ERROR_STATE     /* Invalid token encountered                      */
} DFAState;

/* -------------------------------------------------------
 * TOKEN STRUCTURE
 * ------------------------------------------------------- */
typedef struct {
    TokenType type;
    char value[256];
} Token;

/* -------------------------------------------------------
 * HELPER PREDICATES
 * ------------------------------------------------------- */

/* Returns 1 if c is a valid hexadecimal digit */
int isHexDigit(char c) {
    return (c >= '0' && c <= '9') ||
           (c >= 'A' && c <= 'F') ||
           (c >= 'a' && c <= 'f');
}

/* Returns 1 if c is a valid operator */
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' ||
           c == '/' || c == '=' || c == '<' ||
           c == '>' || c == '!' || c == '%';
}

/* -------------------------------------------------------
 * TRANSITION TABLE (DFA)
 *
 * Conceptual representation of state transitions:
 *
 *  Current State    | Input          | Next State
 * ------------------|----------------|------------------
 *  START            | letter         | ID_STATE
 *  START            | '0'            | ZERO_STATE       <- New
 *  START            | '1'-'9'        | INT_STATE
 *  START            | operator       | OP_STATE
 *  ID_STATE         | letter/digit   | ID_STATE
 *  ID_STATE         | other          | ACCEPT: IDENTIFIER
 *  INT_STATE        | digit          | INT_STATE
 *  INT_STATE        | other          | ACCEPT: INTEGER
 *  ZERO_STATE       | 'x' or 'X'    | HEX_PREFIX_STATE <- New
 *  ZERO_STATE       | digit          | INT_STATE
 *  ZERO_STATE       | other          | ACCEPT: INTEGER (value "0")
 *  HEX_PREFIX_STATE | hex digit      | HEX_STATE        <- New
 *  HEX_PREFIX_STATE | other          | ERROR (e.g., "0x")
 *  HEX_STATE        | hex digit      | HEX_STATE        <- New
 *  HEX_STATE        | non-hex/other  | ACCEPT: HEX      <- New
 *  OP_STATE         | any            | ACCEPT: OPERATOR
 *  ERROR_STATE      | whitespace     | ACCEPT: ERROR
 *
 * ------------------------------------------------------- */

/* -------------------------------------------------------
 * PRINT TOKEN
 * Outputs token in the required format
 * ------------------------------------------------------- */
void printToken(Token t) {
    switch (t.type) {
        case TOKEN_IDENTIFIER:
            printf("IDENTIFIER(%s)\n", t.value);
            break;
        case TOKEN_INTEGER:
            printf("INTEGER(%s)\n", t.value);
            break;
        case TOKEN_HEX:
            /* New token output for hexadecimal numbers */
            printf("HEX(%s)\n", t.value);
            break;
        case TOKEN_OPERATOR:
            printf("OPERATOR(%s)\n", t.value);
            break;
        case TOKEN_LEXICAL_ERROR:
            printf("LEXICAL_ERROR(%s)\n", t.value);
            break;
    }
}

/* -------------------------------------------------------
 * TOKENIZE
 * Core DFA-driven tokenizer. Processes the input string
 * character by character, transitioning through states.
 *
 * Key modification for hex support:
 *   - When a '0' is seen in START, go to ZERO_STATE
 *   - If 'x'/'X' follows in ZERO_STATE, go to HEX_PREFIX_STATE
 *   - If a hex digit follows in HEX_PREFIX_STATE, go to HEX_STATE
 *   - HEX_STATE is the accepting state for TOKEN_HEX
 * ------------------------------------------------------- */
void tokenize(const char *input) {
    int i = 0;
    int len = strlen(input);

    while (i <= len) {
        /* Skip whitespace between tokens */
        while (i < len && input[i] == ' ') i++;
        if (i >= len) break;

        DFAState state = START;
        char buffer[256];
        int bufIdx = 0;

        /* Run DFA for one token */
        while (i <= len) {
            char c = (i < len) ? input[i] : '\0'; /* '\0' signals end */

            switch (state) {

                /* ---- START STATE ---- */
                case START:
                    if (isalpha(c) || c == '_') {
                        /* Begin identifier */
                        buffer[bufIdx++] = c;
                        state = ID_STATE;
                        i++;
                    } else if (c == '0') {
                        /* Leading zero: might be hex (0x...) or just "0" */
                        buffer[bufIdx++] = c;
                        state = ZERO_STATE;         /* DFA modification */
                        i++;
                    } else if (isdigit(c)) {
                        /* Non-zero digit: begin integer */
                        buffer[bufIdx++] = c;
                        state = INT_STATE;
                        i++;
                    } else if (isOperator(c)) {
                        buffer[bufIdx++] = c;
                        state = OP_STATE;
                        i++;
                    } else {
                        /* Unknown character - emit error for single char */
                        buffer[bufIdx++] = c;
                        buffer[bufIdx] = '\0';
                        Token t = {TOKEN_LEXICAL_ERROR, ""};
                        strcpy(t.value, buffer);
                        printToken(t);
                        i++;
                        bufIdx = 0;
                        goto next_token;
                    }
                    break;

                /* ---- IDENTIFIER STATE ---- */
                case ID_STATE:
                    if (isalnum(c) || c == '_') {
                        buffer[bufIdx++] = c;
                        i++;
                    } else {
                        /* Accepting state: emit IDENTIFIER */
                        buffer[bufIdx] = '\0';
                        Token t = {TOKEN_IDENTIFIER, ""};
                        strcpy(t.value, buffer);
                        printToken(t);
                        goto next_token;
                    }
                    break;

                /* ---- INTEGER STATE ---- */
                case INT_STATE:
                    if (isdigit(c)) {
                        buffer[bufIdx++] = c;
                        i++;
                    } else {
                        /* Accepting state: emit INTEGER */
                        buffer[bufIdx] = '\0';
                        Token t = {TOKEN_INTEGER, ""};
                        strcpy(t.value, buffer);
                        printToken(t);
                        goto next_token;
                    }
                    break;

                /* ---- ZERO STATE (DFA modification) ----
                 * Entered after reading a leading '0'.
                 * Decides between:
                 *   0x... -> HEX_PREFIX_STATE
                 *   0[digit] -> INT_STATE  (e.g., 01, 09)
                 *   0 alone  -> emit INTEGER("0")
                 */
                case ZERO_STATE:
                    if (c == 'x' || c == 'X') {
                        /* 0x prefix detected - transition to hex prefix */
                        buffer[bufIdx++] = c;
                        state = HEX_PREFIX_STATE;   /* DFA modification */
                        i++;
                    } else if (isdigit(c)) {
                        /* Treat 0 followed by digit as regular integer */
                        buffer[bufIdx++] = c;
                        state = INT_STATE;
                        i++;
                    } else {
                        /* Just the digit "0" - emit as integer */
                        buffer[bufIdx] = '\0';
                        Token t = {TOKEN_INTEGER, ""};
                        strcpy(t.value, buffer);
                        printToken(t);
                        goto next_token;
                    }
                    break;

                /* ---- HEX PREFIX STATE (DFA modification) ----
                 * Entered after reading '0x' or '0X'.
                 * Requires at least one valid hex digit to proceed.
                 * If no valid hex digit follows, emit LEXICAL_ERROR.
                 */
                case HEX_PREFIX_STATE:
                    if (isHexDigit(c)) {
                        /* First valid hex digit after 0x */
                        buffer[bufIdx++] = c;
                        state = HEX_STATE;          /* DFA modification */
                        i++;
                    } else {
                        /* "0x" with no valid hex digit = error (e.g., "0x", "0xG1") */
                        /* Consume any trailing non-space chars as part of the bad token */
                        while (i < len && !isspace(input[i]) && !isOperator(input[i])) {
                            buffer[bufIdx++] = input[i++];
                        }
                        buffer[bufIdx] = '\0';
                        Token t = {TOKEN_LEXICAL_ERROR, ""};
                        strcpy(t.value, buffer);
                        printToken(t);
                        goto next_token;
                    }
                    break;

                /* ---- HEX STATE (DFA modification) - ACCEPTING ----
                 * Continues consuming valid hex digits.
                 * When a non-hex character is seen, emit TOKEN_HEX.
                 * Note: isalnum non-hex chars (like 'G','Z') are still
                 *       invalid - we consume and emit error in that case.
                 */
                case HEX_STATE:
                    if (isHexDigit(c)) {
                        buffer[bufIdx++] = c;
                        i++;
                    } else if (isalpha(c)) {
                        /* Non-hex letter after hex digits = invalid hex token */
                        /* e.g., 0xG1 -> consume rest and emit error */
                        while (i < len && !isspace(input[i]) && !isOperator(input[i])) {
                            buffer[bufIdx++] = input[i++];
                        }
                        buffer[bufIdx] = '\0';
                        Token t = {TOKEN_LEXICAL_ERROR, ""};
                        strcpy(t.value, buffer);
                        printToken(t);
                        goto next_token;
                    } else {
                        /* Accepting state: emit TOKEN_HEX */
                        buffer[bufIdx] = '\0';
                        Token t = {TOKEN_HEX, ""};
                        strcpy(t.value, buffer);
                        printToken(t);
                        goto next_token;
                    }
                    break;

                /* ---- OPERATOR STATE ---- */
                case OP_STATE: {
                    /* Accepting state: emit OPERATOR */
                    buffer[bufIdx] = '\0';
                    Token t = {TOKEN_OPERATOR, ""};
                    strcpy(t.value, buffer);
                    printToken(t);
                    goto next_token;
                }

                default:
                    i++;
                    break;
            }
        }

        next_token:
            bufIdx = 0; /* Reset buffer for next token */
    }
}

/* -------------------------------------------------------
 * MAIN - Test Cases
 * ------------------------------------------------------- */
int main() {
    printf("===== Test Case 1 =====\n");
    printf("Input: id76 + 0x1F / 45\n");
    printf("Output:\n");
    tokenize("id76 + 0x1F / 45");

    printf("\n===== Test Case 2 =====\n");
    printf("Input: count = 0xAB + 0x100 - 25\n");
    printf("Output:\n");
    tokenize("count = 0xAB + 0x100 - 25");

    printf("\n===== Test Case 3 =====\n");
    printf("Input: 0x + 0xG1 + 0x1A\n");
    printf("Output:\n");
    tokenize("0x + 0xG1 + 0x1A");

    printf("\n===== Valid Hex Cases =====\n");
    printf("Input: 0x1A\n");
    tokenize("0x1A");
    printf("Input: 0xFF\n");
    tokenize("0xFF");
    printf("Input: 0x100\n");
    tokenize("0x100");

    printf("\n===== Invalid Hex Cases =====\n");
    printf("Input: 0x\n");
    tokenize("0x");
    printf("Input: 0xG1\n");
    tokenize("0xG1");

    printf("\n===== Integer vs Hex Differentiation =====\n");
    printf("Input: 123\n");
    tokenize("123");
    printf("Input: 0x123\n");
    tokenize("0x123");

    printf("\n===== Mixed Case =====\n");
    printf("Input: id1 + 0xAB - 45\n");
    tokenize("id1 + 0xAB - 45");

    return 0;
}
