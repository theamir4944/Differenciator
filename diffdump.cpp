#ifndef DIFFDUMP

#define DIFFDUMP

#include "headfile.cpp"


const double delta_x = 0.5;
const double delta_y = 2;
const double eps_delta_y = 2.5;


#define fprintfindump(pattern, ...) fprintf(dotfile, pattern, ##__VA_ARGS__)

void dot_form_header(FILE* dotfile) {

    fprintfindump("node [shape = Mrecord, fontcolor=\"black\", style=\"filled\"]\n");
    fprintfindump("splines = line;\n");
    fprintfindump("nodesep = 1.0;\n");
    fprintfindump("ranksep = 1.0;\n");

    return;

}


#define op_to_char(op, str) case op: op_str_p = str; break

void dot_recursion_dump(FILE* dotfile, node_t* node) {

    if (node == NULL) { return; }

    if (node->nodetype == CONST_TYPE) {
        fprintfindump("\"node%p\" [label = \"%lg\", fillcolor=\"#c0ffc0\", color=\"#008000\"];\n", node, node->nodeval.numval);
    }

    else if (node->nodetype == VARIOUS_TYPE) {
        fprintfindump("\"node%p\" [label = \"%c\", fillcolor=\"#ffc0c0\", color=\"#800000\"];\n", node, node->nodeval.varval);
    }

    else if (node->nodetype == OPERATION_TYPE) {

        const char* op_str_p = "UNKNOWN";
        switch (node->nodeval.opval) {
            op_to_char(ADD, "+");
            op_to_char(SUB, "-");
            op_to_char(MUL, "*");
            op_to_char(DIV, "/");
            op_to_char(POW, "^");
            op_to_char(SQRT, "sqrt");
            op_to_char(LOG, "log");
            op_to_char(SIN, "sin");
            op_to_char(COS, "cos");
            op_to_char(TAN, "tan");
            op_to_char(ARCS, "arcsin");
            op_to_char(ARCC, "arccos");
            op_to_char(ARCT, "arctan");
            default: break;
        }
        
        fprintfindump("\"node%p\" [label = \"%s\", fillcolor=\"#ffffc0\", color=\"#808000\"];\n", node, op_str_p);
    
    }
    
    if (node->leftchild) {
        fprintf(dotfile, "\"node%p\":w -> \"node%p\" [dir = \"none\", color = \"black\"];\n", node, node->leftchild);
        dot_recursion_dump(dotfile, node->leftchild);
    }

    if (node->rightchild) {
        fprintf(dotfile, "\"node%p\":e -> \"node%p\" [dir = \"none\", color = \"black\"];\n", node, node->rightchild);
        dot_recursion_dump(dotfile, node->rightchild);
    }

}

#undef op_to_char
#undef fprintfindump


void dot_dump(node_t* node) {
    
    FILE* dotfile = fopen("tree.dot", "w");
    assert(dotfile != NULL);
    
    fprintf(dotfile, "digraph {\n\n");
    
    dot_form_header(dotfile);
    
    dot_recursion_dump(dotfile, node);
    
    fprintf(dotfile, "\n}");
    
    fclose(dotfile);

    return;
    
}


int get_node_priority(const node_t* node) {

    if (node == NULL || node->nodetype != OPERATION_TYPE) {
        return 4;
    }

    switch (node->nodeval.opval) {
        case ADD:
        case SUB:
            return 1;
        case MUL:
        case DIV:
            return 2;
        case POW:
            return 3;
        default:
            return 4;
    }

}


void dump_child_with_parens(node_t* child, int parent_priority, bool is_right_sub, FILE* stream) {
    
    if (child == NULL) {
        return;
    }

    int child_priority = get_node_priority(child);

    bool need_parens = (child_priority < parent_priority) || (is_right_sub && child_priority == parent_priority);

    if (child->nodetype == CONST_TYPE && child->nodeval.numval < 0 && parent_priority >= 2) {
        need_parens = true;
    }

    if (need_parens) {
        fprintf(stream, "\\left(");
        recursion_tex_dump(child, stream);
        fprintf(stream, "\\right)");
    } 
    else {
        recursion_tex_dump(child, stream);
    }
    
}


#define fprintfintex(pattern, ...)  fprintf(stream, pattern, ##__VA_ARGS__)
#define lefttexdump()               recursion_tex_dump(node->leftchild, stream)
#define righttexdump()              recursion_tex_dump(node->rightchild, stream)

void op_tex_dump(node_t* node, FILE* stream) {

    int cur_priority = get_node_priority(node);

    switch (node->nodeval.opval) {

        case ADD: {
            dump_child_with_parens(node->leftchild, cur_priority, false, stream);
            fprintfintex(" + ");
            dump_child_with_parens(node->rightchild, cur_priority, false, stream);
            break;
        }
        case SUB: {
            dump_child_with_parens(node->leftchild, cur_priority, false, stream);
            fprintfintex(" - ");
            dump_child_with_parens(node->rightchild, cur_priority, true, stream);
            break;
        }
        case MUL: {
            dump_child_with_parens(node->leftchild, cur_priority, false, stream);
            fprintfintex(" \\cdot ");
            dump_child_with_parens(node->rightchild, cur_priority, false, stream);
            break;
        }
        case DIV: {
            fprintfintex("\\dfrac{");
            recursion_tex_dump(node->leftchild, stream);
            fprintfintex("}{");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("}");
            break;
        }
        case POW: {
            fprintfintex("{");
            bool base_needs_parens = (node->leftchild->nodetype == OPERATION_TYPE);

            if (node->leftchild->nodetype == CONST_TYPE && node->leftchild->nodeval.numval < 0) {
                base_needs_parens = true;
            }

            if (base_needs_parens) {
                fprintfintex("\\left(");
                recursion_tex_dump(node->leftchild, stream);
                fprintfintex("\\right)");
            } 
            else {
                recursion_tex_dump(node->leftchild, stream);
            }

            fprintfintex("}^{");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("}");
            break;
        }
        case SQRT: {
            fprintfintex("\\sqrt{");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("}");
            break;
        }
        case LOG: {
            fprintfintex("\\log_{");
            recursion_tex_dump(node->leftchild, stream);
            fprintfintex("}\\left(");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("\\right)");
            break;
        }
        case SIN: {
            fprintfintex("\\sin\\left(");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("\\right)");
            break;
        }
        case COS: {
            fprintfintex("\\cos\\left(");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("\\right)");
            break;
        }
        case TAN: {
            fprintfintex("\\tan\\left(");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("\\right)");
            break;
        }
        case ARCS: {
            fprintfintex("\\arcsin\\left(");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("\\right)");
            break;
        }
        case ARCC: {
            fprintfintex("\\arccos\\left(");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("\\right)");
            break;
        }
        case ARCT: {
            fprintfintex("\\arctan\\left(");
            recursion_tex_dump(node->rightchild, stream);
            fprintfintex("\\right)");
            break;
        }

    }

}


void recursion_tex_dump(node_t* node, FILE* stream) {

    if (node == NULL) { 
        return; 
    }

    switch (node->nodetype) {

        case CONST_TYPE: {
            fprintfintex("%lg", node->nodeval.numval);
            break;
        }
        case VARIOUS_TYPE: {
            fprintfintex("%c", node->nodeval.varval);
            break;
        }
        case OPERATION_TYPE: {
            op_tex_dump(node, stream);
            break;
        }

    }

}


FILE* tex_dump_init(const char* filename) {

    FILE* stream = fopen(filename, "w");
    assert(stream);
    fprintfintex(
        "\\documentclass{article}\n"
        "\\usepackage{amsmath}\n"
        "\\usepackage{graphicx}\n"
        "\\usepackage{breqn}\n"
        "\\usepackage{geometry}"
        "\\usepackage{float}"
        "\\geometry{left=5mm, paperwidth=210mm, paperheight=300mm, right=5mm, top=10mm, bottom=10mm}\n"
        "\\pagestyle{empty}"
        "\\begin{document}\n"
    );
    return stream;
    
}


void tex_paste_png(FILE* stream, const char* pngname) {

    fprintfintex(
        "\\begin{center}"
        "\\includegraphics[width=0.9\\textwidth]{%s}"
        "\\end{center}", pngname
    );

}


void make_a_tex_title(FILE* stream) {

    fprintfintex(
        "\\begin{titlepage}\n"
        "\\thispagestyle{empty}\n"
        "\\begin{center}\n"
        "{\\large MIPT FRuKT\\par}\n"
        "\\vspace{0.5cm}\n"
        "{\\normalsize Kafedra deda\\par}\n"
        "\\end{center}\n"
        "\n\\vfill\n\n"
        "\\begin{center}\n"
    );
    tex_paste_png(stream, "titletex.png");
    fprintfintex(
        "{\\Large \\textbf{ABOUT MY WORK}\\par}\n"
        "\\vspace{0.4cm}\n"
        "{\\LARGE \\textbf{smth really strange, it can differentiate}\\par}\n"
        "\\end{center}\n"
        "\n\\vfill\n\n"
        "\\noindent\n"
        "\\begin{minipage}[t]{0.48\\textwidth}\n"
        "Have been done by:\\\\\n"
        "Student of group 6767\\\\\n"
        "theamir4944\n"
        "\\end{minipage}\n"
        "\\hfill\n"
        "\\begin{minipage}[t]{0.48\\textwidth}\n"
        "\\end{minipage}\n"
        "\n\\vfill\n\n"
        "\\end{titlepage}\n"
    );

}


void tex_dump_destroy(FILE* stream) {

    assert(stream);
    fprintfintex("\n\\end{document}\n");
    fclose(stream);

}


#undef fprintfintex
#undef lefttexdump
#undef righttexdump


void expr_to_gnuplot(node_t* node, FILE* out) {

    if (node == NULL) { fprintf(out, "0"); return; }

    switch (node->nodetype) {
        case CONST_TYPE:
            fprintf(out, "(%.17g)", node->nodeval.numval);
            break;
        case VARIOUS_TYPE:
            fprintf(out, "(%c)", node->nodeval.varval);
            break;
        case OPERATION_TYPE:
            switch (node->nodeval.opval) {
                case ADD: {
                    fprintf(out, "("); expr_to_gnuplot(node->leftchild, out);
                    fprintf(out, "+"); expr_to_gnuplot(node->rightchild, out);
                    fprintf(out, ")"); break;
                }
                case SUB: {
                    fprintf(out, "("); expr_to_gnuplot(node->leftchild, out);
                    fprintf(out, "-"); expr_to_gnuplot(node->rightchild, out);
                    fprintf(out, ")"); break;
                }
                case MUL: {
                    fprintf(out, "("); expr_to_gnuplot(node->leftchild, out);
                    fprintf(out, "*"); expr_to_gnuplot(node->rightchild, out);
                    fprintf(out, ")"); break;
                }
                case DIV: {
                    fprintf(out, "("); expr_to_gnuplot(node->leftchild, out);
                    fprintf(out, "/"); expr_to_gnuplot(node->rightchild, out);
                    fprintf(out, ")"); break;
                }
                case POW: {
                    fprintf(out, "("); expr_to_gnuplot(node->leftchild, out);
                    fprintf(out, "**"); expr_to_gnuplot(node->rightchild, out);
                    fprintf(out, ")"); break;
                }
                case SQRT: {
                    fprintf(out, "sqrt("); expr_to_gnuplot(node->rightchild, out);
                    fprintf(out, ")"); break;
                }
                case LOG: {
                    fprintf(out, "(log(");
                    expr_to_gnuplot(node->rightchild, out);
                    fprintf(out, ")/log(");
                    expr_to_gnuplot(node->leftchild, out);
                    fprintf(out, "))"); break;
                }
                case SIN:  fprintf(out, "sin(");  expr_to_gnuplot(node->rightchild, out); fprintf(out, ")"); break;
                case COS:  fprintf(out, "cos(");  expr_to_gnuplot(node->rightchild, out); fprintf(out, ")"); break;
                case TAN:  fprintf(out, "tan(");  expr_to_gnuplot(node->rightchild, out); fprintf(out, ")"); break;
                case ARCS: fprintf(out, "asin("); expr_to_gnuplot(node->rightchild, out); fprintf(out, ")"); break;
                case ARCC: fprintf(out, "acos("); expr_to_gnuplot(node->rightchild, out); fprintf(out, ")"); break;
                case ARCT: fprintf(out, "atan("); expr_to_gnuplot(node->rightchild, out); fprintf(out, ")"); break;
                default: fprintf(out, "0"); break;
            }
            break;
    }

}


void tree_to_gnuplot_plot3(node_t* node, char var, int order, const char* script_path, const char* png_path) {

    if (node == NULL || script_path == NULL) { return; }

    double x0 = get_var_value(var);
    double xmin = x0 - delta_x;
    double xmax = x0 + delta_x;
    push_var_value(var, x0);

    double f0 = calc_node_with_vars(node);
    double f0min = f0 - delta_y;
    double f0max = f0 + delta_y;

    node_t* deriv = full_diff_calc(node, var);
    double f1 = (deriv != NULL) ? calc_node_with_vars(deriv) : NAN;
    full_destroy_node(deriv);

    node_t* tangent = NULL;
    if (isfinite(f0) && isfinite(f1)) {
        tangent = _ADD(_NUM(f0), _MUL(_NUM(f1), _SUB(_VAR(var), _NUM(x0))));
    }

    node_t* taylor = NULL;
    if (isfinite(f0)) {
        taylor = get_taylor(node, var, order);
    }

    FILE* gp = fopen(script_path, "w");
    if (gp == NULL) {
        if (tangent) {
            full_destroy_node(tangent);
        }
        if (taylor) {
            full_destroy_node(taylor);
        }
        return;
    }

    fprintf(gp, "set terminal pngcairo size 1000, 700\n");
    fprintf(gp, "set output '%s'\n", png_path);
    fprintf(gp, "set grid\n");
    fprintf(gp, "set key outside right\n");
    fprintf(gp, "set samples 2000\n");
    fprintf(gp, "set xlabel '%c'\n", var);
    fprintf(gp, "set ylabel 'y'\n");
    fprintf(gp, "set yrange [%lg:%lg]\n", f0min, f0max);
    fprintf(gp, "plot [%g:%g] \\\n", xmin, xmax);

    int first = 1;
    #define EMIT_SEP() if (! first) {fprintf(gp, ", \\\n"); first = 0;}

    EMIT_SEP();
    fprintf(gp, "  ");
    expr_to_gnuplot(node, gp);
    fprintf(gp, " with lines lw 2 lc rgb '#377eb8' title 'f(%c)',", var);

    if (tangent != NULL) {
        EMIT_SEP();
        fprintf(gp, "  ");
        expr_to_gnuplot(tangent, gp);
        fprintf(gp, " with lines lw 2 lc rgb '#e41a1c' title 'tangent at %c_0=%g',", var, x0);
    }

    if (taylor != NULL) {
        EMIT_SEP();
        fprintf(gp, "  ");
        expr_to_gnuplot(taylor, gp);
        fprintf(gp, " with lines lw 2 lc rgb '#4daf4a' title 'Taylor (n=%d)',", order);
    }

    if (isfinite(f0)) {
        EMIT_SEP();
        fprintf(gp, "  '-' with points pt 7 ps 2 lc rgb 'black' title '(%c_0, f(%c_0))'\n", var, var);
        fprintf(gp, "%g %g\ne\n", x0, f0);
    } 
    else {
        fprintf(gp, "\n");
    }

    #undef EMIT_SEP

    fclose(gp);

    if (tangent) {
        full_destroy_node(tangent);
    }
    if (taylor) {
        full_destroy_node(taylor);
    }
    
}



#endif // DIFFDUMP
