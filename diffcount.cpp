#ifndef DIFFCOUNT

#define DIFFCOUNT

#include "headfile.cpp"


bool is_various_node(node_t* current_node, char varvalue) {
    
    if (current_node == NULL) {
        return false;
    }    
    
    if ((current_node->nodetype == VARIOUS_TYPE) && (current_node->nodeval.varval == varvalue)) {
        return true;
    }    
    
    bool result_1 = is_various_node(current_node->leftchild, varvalue);
    bool result_2 = is_various_node(current_node->rightchild, varvalue);
    
    return (result_1 || result_2);
    
}    


bool is_const_node(node_t* current_node) {

    if (current_node == NULL) {
        return false;
    }    
    
    if (current_node->nodetype == CONST_TYPE) {
        return true;
    }

    bool result_1 = is_const_node(current_node->leftchild);
    bool result_2 = is_const_node(current_node->rightchild);

    return (result_1 * result_2);

}


node_t* node_copy(node_t* orignode, node_t* newparentnode) {

    if (orignode == NULL) {
        return NULL;
    }    

    node_t* newnode = (node_t*) calloc (1, sizeof(node_t));

    if (newnode == NULL) {
        return NULL;
    }    

    newnode->nodetype = orignode->nodetype;
    newnode->nodeval = orignode->nodeval;
    newnode->parentnode = newparentnode; 

    newnode->leftchild = node_copy(orignode->leftchild, newnode);
    newnode->rightchild = node_copy(orignode->rightchild, newnode);

    if (newnode->leftchild)  {
        newnode->leftchild->parentnode = newnode;
    }    
    if (newnode->rightchild) {
        newnode->rightchild->parentnode = newnode;
    }
    
    newnode->parentnode = newparentnode;

    return newnode;

}    


double node_calculate(node_t* current_node) {

    if (current_node == NULL) {
        return NAN;
    }    

    switch (current_node->nodetype) {

        case CONST_TYPE:   return current_node->nodeval.numval;
        case VARIOUS_TYPE: return NAN;

        case OPERATION_TYPE: {

            double calc_left = node_calculate(current_node->leftchild);
            double calc_right = node_calculate(current_node->rightchild);

            switch (current_node->nodeval.opval) {

                case ADD:  return calc_left + calc_right;
                case SUB:  return calc_left - calc_right;
                case MUL:  return calc_left * calc_right;
                case DIV:  return calc_left / calc_right;
                case POW:  return pow(calc_left, calc_right);
                case SQRT: return sqrt(calc_right);
                case LOG:  return log(calc_right) / log(calc_left);
                case SIN:  return sin(calc_right);
                case COS:  return cos(calc_right);
                case TAN:  return tan(calc_right);
                case ARCS: return asin(calc_right);
                case ARCC: return acos(calc_right);
                case ARCT: return atan(calc_right);

            }    
            
        }    

    }    

    return NAN;

}    


void push_var_value(char var, double value) {

    if ('A' <= var && 'Z' >= var) {
        GLOB_VAR_VALS[var - 'A'] = value;
    }
    else if ('a' <= var && 'z' >= var) {
        GLOB_VAR_VALS[var - 'a' + 26] = value;
    }

}


double get_var_value(char var) {

    if ('A' <= var && 'Z' >= var) {
        return GLOB_VAR_VALS[var - 'A'];
    }
    else if ('a' <= var && 'z' >= var) {
        return GLOB_VAR_VALS[var - 'a' + 26];
    }

    return NAN;

}


double calc_node_with_vars(node_t* node) {

    if (node == NULL) { 
        return NAN; 
    }

    switch (node->nodetype) {

        case CONST_TYPE: return node->nodeval.numval;
        case VARIOUS_TYPE: return get_var_value(node->nodeval.varval);

        case OPERATION_TYPE: {

            double leftval = calc_node_with_vars(node->leftchild);
            double rightval = calc_node_with_vars(node->rightchild);

            switch (node->nodeval.opval) {
                case ADD:  return leftval + rightval;
                case SUB:  return leftval - rightval;
                case MUL:  return leftval * rightval;
                case DIV:  return leftval / rightval;
                case POW:  return pow(leftval, rightval);
                case SQRT: return sqrt(rightval);
                case LOG:  return log(rightval) / log(leftval);
                case SIN:  return sin(rightval);
                case COS:  return cos(rightval);
                case TAN:  return tan(rightval);
                case ARCS: return asin(rightval);
                case ARCC: return acos(rightval);
                case ARCT: return atan(rightval);
                default:   return NAN;
            }

        }

        default: return NAN;

    }

}


void full_destroy_node(node_t* current_node) {

    if (current_node == NULL) {
        return;
    }

    else if (current_node->parentnode != NULL) {
        if (current_node == current_node->parentnode->leftchild) {
            current_node->parentnode->leftchild = NULL;
        }
        else {
            current_node->parentnode->rightchild = NULL;
        }
    }

    full_destroy_node(current_node->leftchild);
    full_destroy_node(current_node->rightchild);

    current_node->leftchild  = NULL;
    current_node->rightchild = NULL;

    free(current_node);

}


node_t* partly_destroy_node(node_t* current_node, bool keep_child) {

    node_t* saved_child_p = NULL;
    
    if (keep_child == RIGHT_NODE) {
        saved_child_p = current_node->rightchild;
        current_node->rightchild = NULL;
    }
    else if (keep_child == LEFT_NODE) {
        saved_child_p = current_node->leftchild;
        current_node->leftchild = NULL;
    }

    if (saved_child_p == NULL) {
        full_destroy_node(current_node);
        return NULL;
    }

    saved_child_p->parentnode = current_node->parentnode;

    if (current_node->parentnode) {

        if (current_node == current_node->parentnode->leftchild) {
            current_node->parentnode->leftchild = saved_child_p;
        }
        else {
            current_node->parentnode->rightchild = saved_child_p;
        }

    }

    current_node->parentnode = NULL;
    full_destroy_node(current_node);

    return saved_child_p;
    
}


bool constant_folding(node_t* node) {

    if (node == NULL || node->nodetype != OPERATION_TYPE) {
        return false;
    }

    double newval = node_calculate(node);

    if (isnan(newval)) {
        bool folded_left = constant_folding(node->leftchild);
        bool folded_right = constant_folding(node->rightchild);
        return folded_left || folded_right;
    }
    else {
        node->nodetype = CONST_TYPE;
        node->nodeval.numval = newval;
        full_destroy_node(node->leftchild);
        full_destroy_node(node->rightchild);
        return true;
    }
    
}


bool mul_folding(node_t* node) {

    if (node == NULL) { 
        return false; 
    }
    
    bool folded = false;
    folded = mul_folding(node->leftchild) || folded;
    folded = mul_folding(node->rightchild) || folded;

    if (node->nodetype == OPERATION_TYPE && node->nodeval.opval == MUL) {

        if (node->rightchild->nodetype == CONST_TYPE && node->leftchild->nodetype == OPERATION_TYPE && node->leftchild->nodeval.opval == MUL) {
            node_t* sub_mul = node->leftchild;

            if (sub_mul->rightchild->nodetype == CONST_TYPE) {
                node->rightchild->nodeval.numval *= sub_mul->rightchild->nodeval.numval;
                node->leftchild = sub_mul->leftchild;
                if (node->leftchild) {
                    node->leftchild->parentnode = node;
                }
                free(sub_mul->rightchild);
                free(sub_mul);
                return true;
            }

            if (sub_mul->leftchild->nodetype == CONST_TYPE) {
                node->rightchild->nodeval.numval *= sub_mul->leftchild->nodeval.numval;
                node->leftchild = sub_mul->rightchild;
                if (node->leftchild) {
                    node->leftchild->parentnode = node;
                }
                free(sub_mul->leftchild);
                free(sub_mul);
                return true;
            }
        }

        if (node->leftchild->nodetype == CONST_TYPE && node->rightchild->nodetype == OPERATION_TYPE && node->rightchild->nodeval.opval == MUL) {
            node_t* sub_mul = node->rightchild;

            if (sub_mul->rightchild->nodetype == CONST_TYPE) {
                node->leftchild->nodeval.numval *= sub_mul->rightchild->nodeval.numval;
                node->rightchild = sub_mul->leftchild;
                if (node->rightchild) {
                    node->rightchild->parentnode = node;
                }
                free(sub_mul->rightchild);
                free(sub_mul);
                return true;
            }

            if (sub_mul->leftchild->nodetype == CONST_TYPE) {
                node->leftchild->nodeval.numval *= sub_mul->leftchild->nodeval.numval;
                node->rightchild = sub_mul->rightchild;
                if (node->rightchild) {
                    node->rightchild->parentnode = node;
                }
                free(sub_mul->leftchild);
                free(sub_mul);
                return true;
            }
        }

    }

    return folded;

}


// LOCAL_DSL______________________________________________________________

#define _CNTYPE current_node->nodetype
#define _CNNVAL  current_node->nodeval.numval
#define _CNL    current_node->leftchild
#define _CNR    current_node->rightchild

// _______________________________________________________________________

node_t* only_right_delete(node_t* current_node, nodeinfo_t* curnodeinfo) {

    if (current_node == NULL) {
        return NULL;
    }

    if (curnodeinfo->right_type != CONST_TYPE) {
        return current_node;
    }

    if (IS_EQUAL(curnodeinfo->right_val.numval, 0.0)) {
        switch(curnodeinfo->cur_val.opval) {
            case ADD: case SUB: 
                return partly_destroy_node(current_node, LEFT_NODE);
            case MUL:
                _CNTYPE = CONST_TYPE;
                _CNNVAL = 0.0;
                full_destroy_node(_CNL);
                full_destroy_node(_CNR);
                _CNL = NULL;
                _CNR = NULL;
                return current_node;
            case DIV:
                _CNTYPE = CONST_TYPE;
                _CNNVAL = INFINITY;
                full_destroy_node(_CNL);
                full_destroy_node(_CNR);
                _CNL = NULL;
                _CNR = NULL;
                return current_node;
            case POW:
                _CNTYPE = CONST_TYPE;
                _CNNVAL = 1.0;
                full_destroy_node(_CNL);
                full_destroy_node(_CNR);
                _CNL = NULL;
                _CNR = NULL;
                return current_node;
        }
    }

    if (IS_EQUAL(curnodeinfo->right_val.numval, 1.0)) {
        switch(curnodeinfo->cur_val.opval) {
            case MUL: case DIV: case POW:
                return partly_destroy_node(current_node, LEFT_NODE);
            case LOG:
                _CNTYPE = CONST_TYPE;
                _CNNVAL = 0.0;
                full_destroy_node(_CNL);
                full_destroy_node(_CNR);
                _CNL = NULL;
                _CNR = NULL;
                return current_node;
        }
    }

    return current_node;

}


node_t* with_left_delete(node_t* current_node, nodeinfo_t* curnodeinfo) {

    if (current_node == NULL) {
        return NULL;
    }

    if (curnodeinfo->left_type != CONST_TYPE) {
        return current_node;
    }

    if (IS_EQUAL(curnodeinfo->left_val.numval, 0.0)) {

        switch(curnodeinfo->cur_val.opval) {

            case ADD:
                return partly_destroy_node(current_node, RIGHT_NODE);
            case MUL: case DIV: case POW:
                _CNTYPE = CONST_TYPE;
                _CNNVAL = 0.0;
                full_destroy_node(_CNL);
                full_destroy_node(_CNR);
                _CNL = NULL;
                _CNR = NULL;
                return current_node;

        }

    }

    if (IS_EQUAL(curnodeinfo->left_val.numval, 1.0)) {

        switch(curnodeinfo->cur_val.opval) {

            case MUL:
                return partly_destroy_node(current_node, RIGHT_NODE);
            case POW:
                _CNTYPE = CONST_TYPE;
                _CNNVAL = 1.0;
                full_destroy_node(_CNL);
                full_destroy_node(_CNR);
                _CNL = NULL;
                _CNR = NULL;
                return current_node;
            
        }

    }

    return current_node;

}

#undef _CNTYPE
#undef _CNNVAL
#undef _CNL
#undef _CNR


node_t* delete_neutral_elems(node_t* current_node) {

    if (current_node == NULL) {
        return NULL;
    }

    current_node->leftchild = delete_neutral_elems(current_node->leftchild);
    current_node->rightchild = delete_neutral_elems(current_node->rightchild);
    if (current_node->leftchild) {
        current_node->leftchild->parentnode = current_node;
    }
    if (current_node->rightchild) {
        current_node->rightchild->parentnode = current_node;
    }


    if (current_node->nodetype != OPERATION_TYPE) {
        return current_node;
    }

    nodeinfo_t curnodeinfo = { };
    curnodeinfo.cur_type = current_node->nodetype;
    curnodeinfo.cur_val = current_node->nodeval;

    if (current_node->rightchild != NULL) {
        curnodeinfo.right_type = current_node->rightchild->nodetype;
        curnodeinfo.right_val = current_node->rightchild->nodeval;
    }

    if (current_node->leftchild != NULL) {
        curnodeinfo.left_type = current_node->leftchild->nodetype;
        curnodeinfo.left_val = current_node->leftchild->nodeval;
    }
    
    node_t* res_node = current_node;

    if (curnodeinfo.right_type == CONST_TYPE) {
        res_node = only_right_delete(current_node, &curnodeinfo);
    }

    if (res_node == current_node && current_node->nodetype == OPERATION_TYPE && curnodeinfo.left_type == CONST_TYPE) {
        res_node = with_left_delete(res_node ? res_node : current_node, &curnodeinfo);
    }

    return res_node ? res_node : current_node;

}


node_t* simplify_tree(node_t* root, FILE* dump_stream, char diffvar) {

    bool folded = true;
    int step = 0;

    while (folded) {

        folded = constant_folding(root);
        folded = mul_folding(root) || folded;
        node_t* new_root = delete_neutral_elems(root);

        if (new_root != root) {
            root = new_root;
            folded = true;
        }

        if (dump_stream && folded) {
            step++;
            fprintf(dump_stream, "\\textbf{Simplification step %d:}\n$$ f'(%c) = ", step, diffvar);
            recursion_tex_dump(root, dump_stream);
            fprintf(dump_stream, " $$\n\n");
        }

    }

    return root;

}


node_t* new_node(elemtype_t nodetype, val_un value, node_t* newleftchild, node_t* newrightchild) {

    node_t* new_node_p = (node_t*) calloc (1, sizeof(node_t));

    if (new_node_p == NULL) {
        return NULL;
    }

    new_node_p->leftchild = newleftchild;
    new_node_p->rightchild = newrightchild;

    new_node_p->nodetype = nodetype;
    new_node_p->nodeval = value;

    if (newleftchild) { 
        newleftchild->parentnode  = new_node_p;
    }
    if (newrightchild) { 
        newrightchild->parentnode = new_node_p;
    }

    return new_node_p;

}


node_t* diff_node(node_t* node, char diffvar) {

    switch (node->nodetype) {
        case CONST_TYPE: return _NUM(0); 
        case VARIOUS_TYPE: return (node->nodeval.varval == diffvar) ? _NUM(1) : _NUM(0);
        case OPERATION_TYPE: return op_diff_node(node, diffvar);
        default: return NULL;
    }

}


node_t* op_diff_node(node_t* node, char diffvar) {

    switch (node->nodeval.opval) {
    
        case ADD: {
            return _ADD(_DL, _DR);
        }

        case SUB: {
            return _SUB(_DL, _DR);
        }

        case MUL: {
            node_t* addend_1 = _MUL(_DL, _CR);
            node_t* addend_2 = _MUL(_DR, _CL);
            return _ADD(addend_1, addend_2);
        }

        case DIV: {
            node_t* addend_1 = _MUL(_DL, _CR);
            node_t* addend_2 = _MUL(_DR, _CL);
            node_t* numerator = _SUB(addend_1, addend_2);
            node_t* denominator = _MUL(_CR, _CR);
            return _DIV(numerator, denominator);
        }

        case POW: {
            bool var_base = is_various_node(node->leftchild, diffvar);
            bool var_power = is_various_node(node->rightchild, diffvar);

            if (var_power) {
                if (var_base) {
                    node_t* multiplier_1 = _POW(_CL, _CR);
                    node_t* e = _NUM(M_E);
                    node_t* addend_1 = _MUL(_DR, _LOG(e, _CL));
                    node_t* addend_2 = _MUL(_CR, _DIV(_DL, _CL));
                    node_t* multiplier_2 = _ADD(addend_1, addend_2);
                    return _MUL(multiplier_1, multiplier_2);
                }
                else {
                    node_t* multiplier_1 = _POW(_CL, _CR);
                    node_t* e = _NUM(M_E);
                    node_t* multiplier_2 = _LOG(e, _CL);
                    node_t* multiplier_3 = _DR;
                    return _MUL3(multiplier_1, multiplier_2, multiplier_3); 
                }
            }
            else {
                if (var_base) { 
                    node_t* newpower = _SUB(_CR, _NUM(1));
                    node_t* multiplier_1 = _CR;
                    node_t* multiplier_2 = _POW(_CL, newpower);
                    node_t* multiplier_3 = _DL;
                    return _MUL3(multiplier_1, multiplier_2, multiplier_3); 
                }
                else { 
                    return _NUM(0); 
                }
            }
        }

        case SQRT: {
            node_t* numerator = _DR;
            node_t* multiplier_1 = _NUM(2);
            node_t* multiplier_2 = _SQRT(_CR);
            node_t* denominator = _MUL(multiplier_1, multiplier_2);
            return _DIV(numerator, denominator);
        }

        case LOG: {
            bool var_base = is_various_node(node->leftchild,  diffvar);
            bool var_arg  = is_various_node(node->rightchild, diffvar);

            if (var_arg) {
                if (var_base) {
                    node_t* e = _NUM(M_E);
                    node_t* multiplier_1 = _DIV(_DR, _CR);
                    node_t* multiplier_2 = _LOG(e, _CL);
                    node_t* multiplier_3 = _LOG(e, _CR);
                    node_t* multiplier_4 = _DIV(_DL, _CL);
                    node_t* addend1 = _MUL(multiplier_1, multiplier_2);
                    node_t* addend2 = _MUL(multiplier_3, multiplier_4);
                    node_t* numerator   = _SUB(addend1, addend2);
                    node_t* denominator = _MUL(_LOG(e, _CL), _LOG(e, _CL));
                    return _DIV(numerator, denominator);
                }
                else {
                    node_t* e = _NUM(M_E);
                    node_t* numerator   = _DR;
                    node_t* denominator = _MUL(_CR, _LOG(e, _CL));
                    return _DIV(numerator, denominator);
                }
            }
            else {
                if (var_base) {
                    node_t* e = _NUM(M_E);
                    node_t* numerator   = _MUL3(_LOG(e, _CR), _DL, _NUM(-1));
                    node_t* denominator = _MUL3(_CL, _LOG(e, _CL), _LOG(e, _CL));
                    return _DIV(numerator, denominator);
                }
                else {
                    return _NUM(0);
                }
            }
        }

        case SIN: {
            return _MUL(_COS(_CR), _DR);
        }

        case COS: {
            return _MUL3(_SIN(_CR), _DR, _NUM(-1));
        }

        case TAN: {
            node_t* numerator = _DR;
            node_t* denominator = _POW(_COS(_CR), _NUM(2));
            return _DIV(numerator, denominator);
        }

        case ARCS: {
            node_t* numerator = _DR;
            node_t* undersqrt = _SUB(_NUM(1), _POW(_CR, _NUM(2)));
            node_t* denominator = _SQRT(undersqrt);
            return _DIV(numerator, denominator);
        }

        case ARCC: {
            node_t* numerator = _MUL(_NUM(-1), _DR);
            node_t* undersqrt = _SUB(_NUM(1), _POW(_CR, _NUM(2)));
            node_t* denominator = _SQRT(undersqrt);
            return _DIV(numerator, denominator);
        }

        case ARCT: {
            node_t* numerator = _DR;
            node_t* denominator = _ADD(_NUM(1), _POW(_CR, _NUM(2)));
            return _DIV(numerator, denominator);
        }

        default: {
            return NULL;
        }

    }

}


node_t* full_diff_calc(node_t* node, char diffvar, FILE* dump_stream) {

    node_t* node_c = node_copy(node);

    if (dump_stream) {
        fprintf(dump_stream, "\\section*{Derivative w.r.t. $%c$}", diffvar);
        fprintf(dump_stream, "\\subsection*{Original function}\n$$ f(%c) = ", diffvar);
        recursion_tex_dump(node_c, dump_stream);
        fprintf(dump_stream, " $$\n\n");
    }

    node_c = simplify_tree(node_c);

    if (dump_stream) {
        fprintf(dump_stream, "\\textbf{Simplified function:}\n$$ f(%c) = ", diffvar);
        recursion_tex_dump(node_c, dump_stream);
        fprintf(dump_stream, " $$\n\n");
    }

    node_t* res_node = diff_node(node_c, diffvar);
    full_destroy_node(node_c);

    if (dump_stream) {
        fprintf(dump_stream, "\\textbf{Raw derivative (before simplification):}\n$$ f'(%c) = ", diffvar);
        recursion_tex_dump(res_node, dump_stream);
        fprintf(dump_stream, " $$\n\n");
    }

    res_node = simplify_tree(res_node, dump_stream, diffvar);

    if (dump_stream) {
        fprintf(dump_stream, "\\textbf{The result:}\n$$ f'(%c) = ", diffvar);
        recursion_tex_dump(res_node, dump_stream);
        fprintf(dump_stream, " $$\n\n");
    }

    return res_node;

}


double factorial(int num) {

    if (num == 0 || num == 1) {
        return 1;
    }

    return num * factorial(num - 1);

}


node_t* get_taylor(node_t* node, char diffvar, int addendnum, FILE* dump_stream) {

    assert(! isnan(get_var_value(diffvar)));

    node_t* res_node = _NUM(calc_node_with_vars(node));
    node_t* diffed_node = node;

    if (dump_stream) {
        fprintf(dump_stream, "\\section*{Taylor w.r.t. $%c$ at %lg}", diffvar, get_var_value(diffvar));
        fprintf(dump_stream, "\\subsection*{Original function}\n$$ f(%c) = ", diffvar);
        recursion_tex_dump(node, dump_stream);
        fprintf(dump_stream, " $$\n\n");
    }

    for (int counter = 1; counter <= addendnum; counter++) {
        node_t* prev_diffed = diffed_node;
        diffed_node = full_diff_calc(prev_diffed, diffvar);

        if (prev_diffed != node) { 
            full_destroy_node(prev_diffed);
        }

        if (dump_stream) {
            fprintf(dump_stream, "\n\n$$ f^{(%d)}(%c) = ", counter, diffvar);
            recursion_tex_dump(diffed_node, dump_stream);
            fprintf(dump_stream, " $$\n\n");
        }

        double mult_1 = calc_node_with_vars(diffed_node);
        node_t* mult_2 = _POW(_SUB(_VAR(diffvar), _NUM(get_var_value(diffvar))), _NUM(counter));
        node_t* add_node = _DIV(_MUL(_NUM(mult_1), mult_2), _NUM(factorial(counter)));
        res_node = _ADD(res_node, add_node);

        diffed_node = simplify_tree(diffed_node, dump_stream, diffvar);
    }

    if (diffed_node != node) {
        full_destroy_node(diffed_node);
    }

    if (dump_stream) {
        fprintf(dump_stream, "\\subsection*{Result}\n\n");
        fprintf(dump_stream, "$$ f(%c) \\approx ", diffvar);
        recursion_tex_dump(res_node, dump_stream);
        fprintf(dump_stream, " $$\n\n");
    }

    res_node = simplify_tree(res_node);

    if (dump_stream) {
        fprintf(dump_stream, "\\subsection*{Folded Result}\n\n");
        fprintf(dump_stream, "$$ f(%c) \\approx ", diffvar);
        recursion_tex_dump(res_node, dump_stream);
        fprintf(dump_stream, " $$\n\n");
    }

    return res_node;

}


#endif // DIFFCOUNT
