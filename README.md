There are 9 files in this particular project, granted to me by Vicharak Computers, based in Gujarat for the position of Systems Software Development program. The files are:
1. Lexer.h
2. Lexer.c
3. Parser.h
4. Parser.c
5. Semantics.h
6. Semantics.c
7. Codegen.h
8. Codegen.c
9. Main.c

Step-by-step task of completing the project:
1. Cloned the repo provided by Vicharak Compuyers
2. Wrote a simple 8-bit assembly program with the help of the repo provided
3. Converted the assembly code to the relative machine code with the help of help of CMD commands and saved the machine code in memory.list file
4. Check the machine code opcode by opcode to parameters.v file
5. After some unsuccessful attempts, the program worked fine

Advancing towards the simplelang compiler:
1. Preparing the lexer. The lexer is responsible for tokeninzing the file into a set of tokens. There were 15 set of tokens that I take and these were:
   TOKEN_INT, TOKEN_IDENTIFIER, TOKEN_IF, TOKEN_ELSE, TOKEN_PLUS, TOKEN_MINUS, TOKEN_EQUAL, TOKEN_ASSIGN, TOKEN_SEMICOLON, TOKEN_LPAREN, TOKEN_RPAREN, TOKEN_LBRACE, TOKEN_RBRACE, TOKEN_EOF, TOKEN_UNKONWN
2. Preparing the parser and building the AST (Abstract Syntax Tree) for the lexer. There were 6 types of ASTs as AST_IDENTIFIER, AST_NUMBER, AST_ASSIGN, AST_OPERATION, AST_IF
3. Then after preparing the recursive AST, it was the time to print it by using printAST function with proper indentation
4. Then I moved on to the semantics.h and semantics.c that handles semantics error. Right now, it only handles one error and that is variable used before declaration. All semantics is done with the help
   of symbol table
5. Finally, I needed to convert the AST to  the 8-bit assembly code by the proper use of opcodes that was provided to me via the repo. This was the most difficult part for me as far as building this
   minimal project is concerned mainly because of 2 things. The first was because of 8-bit instruction set and the instruction set was quite confusing due to the use of mov M A and mov A M instructions
   because I have coded in NASM x86 assembly and the instruction set was quite simple for me for that. The second reason was mainly because of label making part as preparing the logic for that was quite
   hectic for me.
6. So, after all these, I tried to run the assembly program to the machine code that was stored in memory.list but because it was throwing some error always, I need to make some changes
   to asm.py file and after some unsuccessful attempts the program successfulyy ran.
