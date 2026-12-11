#include "difftext.cpp"
#include "diffdump.cpp"
#include "diffcount.cpp"


int main() {

    const char* filename = "function.txt";
    struct file_info data = { };
    assert(text_to_buffer(filename, &data) == 0);
    fclose(data.file_read_from);

    node_t* root = get_tree(data.buffer);

    dot_dump(root);
    
    char diffvar = 'x';
    double varvalue = 1;
    int num_taylor = 3;

    FILE* stream = tex_dump_init("report.tex");
    if (stream == NULL) {
        fprintf(stderr, "Cannot open report.tex for writing\n");
        return 1;
    }
    make_a_tex_title(stream);
    
    push_var_value(diffvar, varvalue);
    
    full_diff_calc(root, diffvar, stream);

    get_taylor(root, diffvar, num_taylor, stream);
    
    tree_to_gnuplot_plot3(root, diffvar, num_taylor, "plot3.gp", "plot3.png");
    system("\"C:\\msys64\\clang64\\bin\\gnuplot.exe\" plot3.gp");
    tex_paste_png(stream, "plot3.png");

    tex_dump_destroy(stream);

    return 0;

}

