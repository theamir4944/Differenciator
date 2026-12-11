#ifndef HEADFILECPP

#define HEADFILECPP


#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <ctype.h>
#include <assert.h>
#include <sys/stat.h>
#include <string.h>


enum operation_t {

    ADD, SUB, MUL, DIV,
    POW, SQRT, LOG,
    SIN, COS, TAN,
    ARCS, ARCC, ARCT, // arcsin, arccos, arctan

};


enum elemtype_t {

    EMPTY_TYPE,
    CONST_TYPE,
    VARIOUS_TYPE,
    OPERATION_TYPE

};


union val_un {

    double numval;
    char varval;
    operation_t opval;

};


struct node_t {

    node_t* leftchild;
    node_t* rightchild;
    node_t* parentnode;
    elemtype_t nodetype;
    val_un nodeval;

};


struct nodeinfo_t {
    val_un cur_val;
    val_un right_val;
    val_un left_val;
    elemtype_t cur_type;
    elemtype_t left_type;
    elemtype_t right_type;
};


#define IS_EQUAL(num1, num2)    (fabs((num1) - (num2)) < EPSILON)


const bool LEFT_NODE = false;
const bool RIGHT_NODE = true;
const double EPSILON = 1e-9;

const int screen_width = 1000;
const int screen_height = 700;

double GLOB_VAR_VALS[52] = { };


// DSL_______________________________________________________________________________________________________________________________________________________

val_un makenum(double num) {
    val_un res = { };
    res.numval = num;
    return res;
}


val_un makevar(char var) {
    val_un res = { };
    res.varval = var;
    return res;
}


val_un makeop(operation_t theop) {
    val_un res = { };
    res.opval = theop;
    return res;
}


#define _NUM(x)         new_node(CONST_TYPE, makenum(x), NULL, NULL)
#define _VAR(x)         new_node(VARIOUS_TYPE, makevar(x), NULL, NULL)

#define _ADD(x, y)      new_node(OPERATION_TYPE, makeop(ADD), x, y)
#define _SUB(x, y)      new_node(OPERATION_TYPE, makeop(SUB), x, y)
#define _MUL(x, y)      new_node(OPERATION_TYPE, makeop(MUL), x, y)
#define _DIV(x, y)      new_node(OPERATION_TYPE, makeop(DIV), x, y)

#define _POW(x, y)      new_node(OPERATION_TYPE, makeop(POW), x, y)
#define _SQRT(x)        new_node(OPERATION_TYPE, makeop(SQRT), NULL, x)
#define _LOG(x, y)      new_node(OPERATION_TYPE, makeop(LOG), x, y)

#define _SIN(x)         new_node(OPERATION_TYPE, makeop(SIN), NULL, x)
#define _COS(x)         new_node(OPERATION_TYPE, makeop(COS), NULL, x)
#define _TAN(x)         new_node(OPERATION_TYPE, makeop(TAN), NULL, x)

#define _ARCS(x)        new_node(OPERATION_TYPE, makeop(ARCS), NULL, x)
#define _ARCC(x)        new_node(OPERATION_TYPE, makeop(ARCC), NULL, x)
#define _ARCT(x)        new_node(OPERATION_TYPE, makeop(ARCT), NULL, x)

#define _DL             diff_node(node->leftchild, diffvar)
#define _DR             diff_node(node->rightchild, diffvar)

#define _CL             node_copy(node->leftchild, node)
#define _CR             node_copy(node->rightchild, node)

#define _MUL3(x, y, z)  _MUL(_MUL(x, y), z)

// DSL_END____________________________________________________________________________________________________________________________________________________


// diffcount.cpp

bool is_various_node(node_t* current_node, char varvalue);
bool is_const_node(node_t* current_node);
node_t* node_copy(node_t* orignode, node_t* newparentnode = NULL);
double node_calculate(node_t* current_node);
void push_var_value(char var, double value);
double get_var_value(char var);
double calc_node_with_vars(node_t* node);
void full_destroy_node(node_t* current_node);
node_t* partly_destroy_node(node_t* current_node, bool keep_child);
bool constant_folding(node_t* node);
bool mul_folding(node_t* node);
node_t* only_right_delete(node_t* current_node, nodeinfo_t* curnodeinfo);
node_t* with_left_delete(node_t* current_node, nodeinfo_t* curnodeinfo);
node_t* delete_neutral_elems(node_t* current_node);
node_t* simplify_tree(node_t* root, FILE* dump_stream = NULL, char diffvar = 'x');
node_t* new_node(elemtype_t type, val_un value, node_t* newleftchild, node_t* newrightchild);
node_t* diff_node(node_t* node, char diffvar);
node_t* op_diff_node(node_t* node, char diffvar);
node_t* full_diff_calc(node_t* node, char diffvar, FILE* dump_stream = NULL);
double factorial(int num);
node_t* get_taylor(node_t* node, char diffvar, int addendnum, FILE* dump_stream = NULL);

// diffdump.cpp

void dot_form_header(FILE* dotfile);
void dot_recursion_dump(FILE* dotfile, node_t* node);
void dot_dump(node_t* node);
void op_tex_dump(node_t* node, FILE* stream);
void recursion_tex_dump(node_t* node, FILE* stream);
FILE* tex_dump_init(const char* filename = "dump.tex");
void tex_paste_png(FILE* stream, const char* pngname);
void make_a_tex_title(FILE* stream);
void tex_dump_destroy(FILE* stream);
void expr_to_gnuplot(node_t* node, FILE* out);
void tree_to_gnuplot_plot3(node_t* node, char var, int order, const char* script_path, const char* png_path);

// difftext.cpp

node_t* create_numnode(double value);
node_t* create_varnode(char value);
node_t* create_opnode(operation_t value);

    // Parcing

    node_t* get_number(void);
    node_t* get_sum(void);
    node_t* get_product(void);
    node_t* get_brackets(void);
    node_t* get_various(void);
    node_t* get_power(void);
    node_t* get_function(void);

struct file_info;
size_t open_and_stat(const char* file_read_name, file_info* data);
int text_to_buffer(const char* file_read_name, file_info* data);

FILE* GLOB_tex_file = NULL;


#endif // HEADFILECPP
