#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXTOK 10000
#define MAXLEN 256

typedef struct {
    char type[MAXLEN];
    char lexeme[MAXLEN];
} Token;

Token tokens[MAXTOK];
int tcount = 0;
int pos = 0;

void load_tokens_from_stdin(){
    char line[MAXLEN];
    while(fgets(line, sizeof(line), stdin)){
        char *p = strchr(line,'<');
        char *q = strchr(line,'>');
        if(!p || !q) continue;

        char inside[MAXLEN]; 
        memset(inside,0,sizeof(inside));
        strncpy(inside, p+1, q - (p+1));

        char *comma = strchr(inside, ',');
        if(!comma) continue;

        *comma = '\0';
        char *type = inside;
        char *lex = comma+1;

        while(*lex && isspace((unsigned char)*lex)) lex++;

        char *end;
        end = type + strlen(type)-1; 
        while(end>type && isspace((unsigned char)*end)){ *end = '\0'; end--; }

        end = lex + strlen(lex)-1; 
        while(end>lex && isspace((unsigned char)*end)){ *end = '\0'; end--; }

        strncpy(tokens[tcount].type, type, MAXLEN-1);
        strncpy(tokens[tcount].lexeme, lex, MAXLEN-1);

        tcount++;
        if(tcount >= MAXTOK) break;
    }
}

Token *cur(){ return (pos < tcount) ? &tokens[pos] : NULL; }
void advance(){ if(pos < tcount) pos++; }

int accept(const char *tt){
    Token *t = cur();
    if(!t) return 0;
    if(strcmp(t->type, tt) == 0){ advance(); return 1; }
    return 0;
}

int expect(const char *tt){
    if(accept(tt)) return 1;
    Token *t = cur();
    if(t){
        printf("Syntax Error: expected %s but found <%s, %s> at token %d\n", 
            tt, t->type, t->lexeme, pos+1);
    } else {
        printf("Syntax Error: expected %s but found <EOF>\n", tt);
    }
    exit(1);
}

/* Grammar rules same as before */

void parse_program();
void parse_func();
void parse_block();
void parse_decls();
void parse_decl();
void parse_decl_tail();
void parse_stmts();
void parse_stmt();
void parse_if();
void parse_return();
void parse_assign();
void parse_expr();
void parse_exprp();
void parse_relterm();
void parse_reltermp();
void parse_term();

void parse_program(){
    parse_func();
    if(pos != tcount){
        Token *t=cur();
        printf("Syntax Error: extra tokens starting at <%s, %s>\n", t->type, t->lexeme);
        exit(1);
    }
}

void parse_func(){
    if(!accept("KEYWORD") || strcmp(tokens[pos-1].lexeme,"int")!=0){
        printf("Syntax Error: expected 'int' at function start\n"); exit(1);
    }
    if(!accept("KEYWORD") || strcmp(tokens[pos-1].lexeme,"main")!=0){
        printf("Syntax Error: expected 'main' after int\n"); exit(1);
    }
    expect("SPECIAL CHARACTER");
    if(strcmp(tokens[pos-1].lexeme,"(")!=0){ printf("Syntax Error: expected '('\n"); exit(1); }
    expect("SPECIAL CHARACTER");
    if(strcmp(tokens[pos-1].lexeme,")")!=0){ printf("Syntax Error: expected ')'\n"); exit(1); }

    parse_block();
}

void parse_block(){
    expect("SPECIAL CHARACTER"); 
    if(strcmp(tokens[pos-1].lexeme,"{")!=0){ printf("Syntax Error: expected '{'\n"); exit(1); }

    parse_decls();
    parse_stmts();

    expect("SPECIAL CHARACTER");
    if(strcmp(tokens[pos-1].lexeme,"}")!=0){ printf("Syntax Error: expected '}'\n"); exit(1); }
}

void parse_decls(){
    while(cur() && strcmp(cur()->type,"KEYWORD")==0 && strcmp(cur()->lexeme,"int")==0){
        parse_decl();
    }
}

void parse_decl(){
    expect("KEYWORD"); 
    expect("IDENTIFIER");

    parse_decl_tail();

    expect("SPECIAL CHARACTER");
    if(strcmp(tokens[pos-1].lexeme,";")!=0){
        printf("Syntax Error: expected ';' after declaration\n"); exit(1);
    }
}

void parse_decl_tail(){
    while(cur() && strcmp(cur()->type,"SPECIAL CHARACTER")==0 
          && strcmp(cur()->lexeme,",")==0){
        advance();
        expect("IDENTIFIER");
    }
}

void parse_stmts(){
    while(cur() && (
        strcmp(cur()->type,"IDENTIFIER")==0 ||
        (strcmp(cur()->type,"KEYWORD")==0 && 
        (strcmp(cur()->lexeme,"if")==0 || strcmp(cur()->lexeme,"return")==0))
    )){
        parse_stmt();
    }
}

void parse_stmt(){
    if(cur() && strcmp(cur()->type,"IDENTIFIER")==0){
        parse_assign();
        expect("SPECIAL CHARACTER");
        if(strcmp(tokens[pos-1].lexeme,";")!=0){
            printf("Syntax Error: expected ';' after assignment\n"); exit(1);
        }
    }
    else if(cur() && strcmp(cur()->type,"KEYWORD")==0 && strcmp(cur()->lexeme,"if")==0){
        parse_if();
    }
    else if(cur() && strcmp(cur()->type,"KEYWORD")==0 && strcmp(cur()->lexeme,"return")==0){
        parse_return();
        expect("SPECIAL CHARACTER");
        if(strcmp(tokens[pos-1].lexeme,";")!=0){
            printf("Syntax Error: expected ';' after return\n"); exit(1);
        }
    } 
    else {
        Token *t = cur();
        printf("Syntax Error: unexpected token <%s, %s> in statement\n", t->type, t->lexeme);
        exit(1);
    }
}

void parse_if(){
    expect("KEYWORD");
    expect("SPECIAL CHARACTER");  
    if(strcmp(tokens[pos-1].lexeme,"(")!=0){ printf("Syntax Error: expected '('\n"); exit(1); }

    parse_expr();

    expect("SPECIAL CHARACTER");  
    if(strcmp(tokens[pos-1].lexeme,")")!=0){ printf("Syntax Error: expected ')'\n"); exit(1); }

    parse_block();

    if(cur() && strcmp(cur()->type,"KEYWORD")==0 && strcmp(cur()->lexeme,"else")==0){
        advance();
        parse_block();
    }
}

void parse_return(){
    expect("KEYWORD");
    parse_expr();
}

void parse_assign(){
    expect("IDENTIFIER");
    expect("SPECIAL CHARACTER");
    if(strcmp(tokens[pos-1].lexeme,"=")!=0){
        printf("Syntax Error: expected '=' in assignment\n"); exit(1);
    }
    parse_expr();
}

void parse_expr(){
    parse_relterm();
    parse_exprp();
}

void parse_exprp(){
    while(cur() && strcmp(cur()->type,"SPECIAL CHARACTER")==0 &&
         (strcmp(cur()->lexeme,"+")==0 || 
          strcmp(cur()->lexeme,"-")==0 ||
          strcmp(cur()->lexeme,"==")==0)){
        advance();
        parse_relterm();
    }
}

void parse_relterm(){
    parse_term();
    parse_reltermp();
}

void parse_reltermp(){
    while(cur() && strcmp(cur()->type,"SPECIAL CHARACTER")==0 &&
         (strcmp(cur()->lexeme,"*")==0 ||
          strcmp(cur()->lexeme,"/")==0)){
        advance();
        parse_term();
    }
}

void parse_term(){
    if(cur() && strcmp(cur()->type,"IDENTIFIER")==0){ advance(); return; }
    if(cur() && strcmp(cur()->type,"NUMBER")==0){ advance(); return; }

    if(cur() && strcmp(cur()->type,"SPECIAL CHARACTER")==0 && strcmp(cur()->lexeme,"(")==0){
        advance();
        parse_expr();
        expect("SPECIAL CHARACTER");
        if(strcmp(tokens[pos-1].lexeme,")")!=0){
            printf("Syntax Error: expected ')'\n"); exit(1);
        }
        return;
    }

    Token *t = cur();
    printf("Syntax Error: unexpected token <%s, %s> in term\n", t->type, t->lexeme);
    exit(1);
}

int main(){
    load_tokens_from_stdin();
    if(tcount == 0){
        printf("No tokens found.\n");
        return 1;
    }
    parse_program();
    printf("Parsing completed: Accepted (no syntax errors)\n");
    return 0;
}
