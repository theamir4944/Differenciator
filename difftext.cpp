#ifndef DIFFTEXT

#define DIFFTEXT

#include "headfile.cpp"


size_t GLOB_IND = 0;
const char* GLOB_STR = NULL;


node_t* create_numnode(double value) {

    if (isnan(value)) { return NULL; }

    node_t* new_node_p = (node_t*) calloc (1, sizeof(node_t));
    
    if (new_node_p == NULL) { return NULL; }
    
    new_node_p->nodetype = CONST_TYPE;
    new_node_p->nodeval.numval = value;
    
    return new_node_p;

}


node_t* create_varnode(char value) {

    node_t* new_node_p = (node_t*) calloc (1, sizeof(node_t));
    
    if (new_node_p == NULL) { return NULL; }
    
    new_node_p->nodetype = VARIOUS_TYPE;
    new_node_p->nodeval.varval = value;
    
    return new_node_p;

}


node_t* create_opnode(operation_t value) {

    node_t* new_node_p = (node_t*) calloc (1, sizeof(node_t));
    
    if (new_node_p == NULL) { return NULL; }
    
    new_node_p->nodetype = OPERATION_TYPE;
    new_node_p->nodeval.opval = value;
    
    return new_node_p;

}


node_t* get_number() { 

    double frac_coef = 1;
    char cur_char = GLOB_STR[GLOB_IND];
    double val = ('0' <= cur_char && cur_char <= '9') ? 0 : NAN;

    while ('0' <= cur_char && cur_char <= '9') {
        GLOB_IND++;
        val = 10 * val + (cur_char - '0');
        cur_char = GLOB_STR[GLOB_IND];
    }

    if (cur_char == '.' || cur_char == ',') {

        GLOB_IND++;
        cur_char = GLOB_STR[GLOB_IND];

        while ('0' <= cur_char && cur_char <= '9') {
            GLOB_IND++;
            frac_coef *= 0.1;
            val += frac_coef * (cur_char - '0');
            cur_char = GLOB_STR[GLOB_IND];
        }

    }

    return create_numnode(val);

}


node_t* get_various() {

    char cur_char = GLOB_STR[GLOB_IND];

    if (isalpha(cur_char)) {
        GLOB_IND++;
        return create_varnode(cur_char);
    }

    return NULL;

}


node_t* get_sum() {

    node_t* left_child = get_product();
    node_t* right_child = NULL;

    node_t* res_node = left_child;
    
    char cur_char = GLOB_STR[GLOB_IND];

    while (cur_char == '+' || cur_char == '-') {

        GLOB_IND++;
        right_child = get_product();

        if (cur_char == '+') { res_node = create_opnode(ADD); }
        else { res_node = create_opnode(SUB); }

        res_node->leftchild = left_child;
        res_node->rightchild = right_child;

        left_child = res_node;

        cur_char = GLOB_STR[GLOB_IND];

    }

    return res_node;

}


node_t* get_product() {

    node_t* left_child = get_power();
    node_t* right_child = NULL;

    node_t* res_node = left_child;
    
    char cur_char = GLOB_STR[GLOB_IND];

    while (cur_char == '*' || cur_char == '/') {

        GLOB_IND++;
        right_child = get_power();

        if (cur_char == '*') { res_node = create_opnode(MUL); }
        else { res_node = create_opnode(DIV); }
        
        res_node->leftchild = left_child;
        res_node->rightchild = right_child;

        left_child = res_node;

        cur_char = GLOB_STR[GLOB_IND];
    
    }

    return res_node;

}


node_t* get_brackets() {

    char cur_char = GLOB_STR[GLOB_IND];
    node_t* res_node = NULL;

    if (isalpha(cur_char)) { res_node = get_various(); }

    else if (isdigit(cur_char)) { res_node = get_number(); }

    else if (cur_char != '(' && cur_char != '[' && cur_char != '{') { ; }

    else { 

        #define check_compliance(brac_1, brac_2)    case brac_1: if (GLOB_STR[GLOB_IND] != brac_2) { full_destroy_node(res_node); return NULL; } GLOB_IND++; break;

        GLOB_IND++;
        res_node = get_sum();
        switch(cur_char) {
            check_compliance('(', ')');
            check_compliance('[', ']');
            check_compliance('{', '}');
            default: break;
        }

        #undef check_compliance

    }

    return res_node;

}


node_t* get_tree(const char* string) {

    GLOB_STR = string;
    GLOB_IND = 0;

    node_t* res_node = get_sum();

    if (GLOB_STR[GLOB_IND] != '$') { return NULL; }

    GLOB_IND++;

    return res_node;

}


node_t* get_power() {

    node_t* left_child = get_function();
    node_t* right_child = NULL;

    node_t* res_node = left_child;
    
    char cur_char = GLOB_STR[GLOB_IND];

    while (cur_char == '^') {

        GLOB_IND++;
        right_child = get_power();

        res_node = create_opnode(POW);
        
        res_node->leftchild = left_child;
        res_node->rightchild = right_child;

        left_child = res_node;

        cur_char = GLOB_STR[GLOB_IND];
    
    }

    return res_node;

}


node_t* get_function() {

    int delta_index = 0;
    char func_name[10] = { };
    
    sscanf(GLOB_STR + GLOB_IND, "%8[^($]%n", func_name, &delta_index);
    GLOB_IND += delta_index;

    node_t* res_node = NULL;

    if (! strcmp("sqrt", func_name)) {
        res_node = create_opnode(SQRT);
    }
    else if (! strcmp("sin", func_name)) {
        res_node = create_opnode(SIN);
    }
    else if (! strcmp("cos", func_name)) {
        res_node = create_opnode(COS);
    }
    else if (! strcmp("tan", func_name) || ! strcmp("tg", func_name)) {
        res_node = create_opnode(TAN);
    }
    else if (! strcmp("asin", func_name) || ! strcmp("arcsin", func_name)) {
        res_node = create_opnode(ARCS);
    }
    else if (! strcmp("acos", func_name) || ! strcmp("arccos", func_name)) {
        res_node = create_opnode(ARCC);
    }
    else if (! strcmp("atan", func_name) || ! strcmp("arctan", func_name) || 
             ! strcmp("atg", func_name) || ! strcmp("arctg", func_name)) {
        res_node = create_opnode(ARCT);
    }
    else if (! strcmp("log", func_name)) {
        res_node = create_opnode(LOG);
        res_node->leftchild = get_brackets();
    }
    else {
        GLOB_IND -= delta_index;
        return get_brackets();
    }

    res_node->rightchild = get_brackets();

    return res_node;

}


struct line_data {
    char* pointer;
    size_t line_len;
};


struct file_info {
    line_data* string_pointers;
    char* zero_buffer;
    char* buffer; 
    char* p_buffer; 
    FILE* file_read_from;
    size_t num_char_in_file; 
    size_t lines_in_text; 
    size_t addr_index; 
};


size_t open_and_stat(const char* file_read_name, file_info* data) {
    
    struct stat txt_inf = { };
    data->file_read_from = fopen(file_read_name, "r");

    if (data->file_read_from == NULL) {
        return EOF;
    }

    stat(file_read_name, &txt_inf);

    return txt_inf.st_size / sizeof(char);

}


int text_to_buffer(const char* file_read_name, file_info* data) {

    assert(file_read_name != NULL);
    assert(data != NULL);

    data->num_char_in_file = open_and_stat(file_read_name, data);
    assert(data->num_char_in_file != EOF);

    data->zero_buffer = (char*) calloc (data->num_char_in_file + 2, sizeof(char));
    data->buffer = (data->zero_buffer) + 1;

    data->num_char_in_file = fread((void*)(data->buffer), sizeof(char), data->num_char_in_file, data->file_read_from);
    assert(data->num_char_in_file != EOF);

    data->p_buffer = (char*) realloc ((void*)(data->zero_buffer), sizeof(char) * (data->num_char_in_file + 1)) + 1;

    if (data->p_buffer == NULL) {
        printf("ERROR:\n");
        printf("File: main_onegin.cpp ; Function: int main() ; Line: 122\n");
        printf("%s", strerror(EADDRNOTAVAIL));
        return EADDRNOTAVAIL;
    }
    else {
        data->buffer = data->p_buffer;
        data->p_buffer = NULL;
    }

    return 0;

}


#endif // DIFFTEXT

