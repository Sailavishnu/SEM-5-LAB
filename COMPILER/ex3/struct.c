// The easiest way to understand it: the lexer has a memory, and the states are its memory. Each state answers one question: "what is the next word going to be?"

// THE PROBLEM

// Look at the two inputs:

// ```
// point p1;
// struct point p1;
// ```

// The word "p1" is identical in both. The only way to know whether it is a normal variable or a structure variable is to look at what came before it. A plain lexer has no memory of earlier words. A start condition gives it that memory.

// THE FOUR STATES

// The names are only labels I invented. You could call them A, B, C if you like. What matters is what each one means:

// INITIAL: the starting state. Nothing special has happened yet. The next word is a type name (like "point").
// NORMAL: I just saw a type name, like "point". So the next word is a normal variable.
// TAG: I just saw the word "struct". So the next word is the struct's name (like "point").
// STRUCTVAR: I just saw "struct point". So the next word is a structure variable.

// Why are there two states after "struct" (TAG and STRUCTVAR)? Because "struct point p1" has two words after struct: first "point", then "p1". Each word needs its own step, so each step needs its own state.

// WALKING THROUGH "point p1;"

// 1. State is INITIAL. Word "point" comes. Only the rule {ID} is active, so it fires and runs BEGIN(NORMAL). Now the lexer's memory says: "next word is a normal variable".
// 2. Word "p1" comes. We are in NORMAL, so the rule <NORMAL>{ID} fires. It prints "normal variable : p1" and goes back to INITIAL.

// WALKING THROUGH "struct point p1;"

// 1. State is INITIAL. Word "struct" comes. The rule "struct" fires and runs BEGIN(TAG). Memory: "next word is the struct's name".
// 2. Word "point" comes. We are in TAG, so <TAG>{ID} fires. It prints nothing and runs BEGIN(STRUCTVAR). Memory: "next word is the structure variable".
// 3. Word "p1" comes. We are in STRUCTVAR, so <STRUCTVAR>{ID} fires. It prints "structure variable : p1" and goes back to INITIAL.

// The same word "p1" gave two different outputs, because the state was different when it arrived.

// WHY %x (EXCLUSIVE)?

// This is the key question. Look at these two rules in the file:

// ```
// {ID}             { BEGIN(NORMAL); }
// <NORMAL>{ID}     { printf("normal variable ..."); }
// ```

// Imagine we are in the NORMAL state and "p1" comes. Both rules match "p1", with the same length.

// If the state were declared with %s (inclusive), the plain {ID} rule would stay active inside NORMAL too. When two rules tie, the first one in the file wins. The plain {ID} rule is written first, so it would win. It would just run BEGIN(NORMAL) again and never print anything. The program would be wrong.

// With %x (exclusive), the plain {ID} rule is switched off inside NORMAL, TAG and STRUCTVAR. Only the rules marked with that state's name can fire. So there is only one possible rule for "p1" in each state, and no clash.

// In short: %x means "in this state, forget all the normal rules".

// WHY <*> ?

// Because of %x, the whitespace rule and the catch-all rule would also be switched off inside NORMAL, TAG and STRUCTVAR. Then the space between "point" and "p1" would not be skipped. The rule <*>[ \t\n]+ means "this rule works in every state", so spaces, new lines and symbols like ";" are skipped everywhere.

// WHY "struct" IS WRITTEN BEFORE {ID}

// In INITIAL, the word "struct" matches both rules, with the same length. The first rule wins, so "struct" must come first. If you swap them, "struct" would be read as a normal type name, and "struct point p1" would give the wrong answer.

// ONE-LINE SUMMARY TO REMEMBER

// Each state means "what I expect next". A word changes the state, and the state decides what the next word means.

// Try this to test yourself: trace the input "struct node n1;" by hand on paper, writing the state after each word. You should end with "structure variable : n1". If you want, send me your trace and I will check it.






%{
#include <stdio.h>
%}

%option noyywrap

%x NORMAL TAG STRUCTVAR

ID   [a-zA-Z_][a-zA-Z0-9_]*

%%

<*>[ \t\n]+      { }

"struct"         { BEGIN(TAG); }

{ID}             { BEGIN(NORMAL); }

<NORMAL>{ID}     { printf("normal variable : %s\n", yytext);
                   BEGIN(INITIAL); }

<TAG>{ID}        { BEGIN(STRUCTVAR); }

<STRUCTVAR>{ID}  { printf("structure variable : %s\n", yytext);
                   BEGIN(INITIAL); }

<*>.             { }

%%

int main()
{
    yylex();
    return 0;
}