// example_dir.c - choose a folder
//
//   ./example_dir [-s scale] [folder]
//
//   ./example_dir                      from the current folder
//   ./example_dir -s 2 /usr            double size
//
// Enter or click opens a folder; the "." entry at the top chooses the folder
// being shown. Files are listed too, but can't be chosen.
//
// Prints the chosen path; the exit status is 0 if one was chosen, else 1.

// Override visual defaults BEFORE including xfileselect.c
#define FC_DEFAULT_WIDTH        450
#define FC_DEFAULT_HEIGHT       300

// Include the implementation exactly once in one translation unit:
#include "xfileselect.c"

int main(int argc, char **argv) {
    int opt;

    while ((opt = getopt(argc, argv, "s:")) != -1) {
        if (opt == 's') {
            x11_filechooser_font(&FC_FONT, atoi(optarg));
        } else {
            fprintf(stderr, "usage: %s [-s scale] [folder]\n", argv[0]);
            return 2;
        }
    }

    char *path = x11_filechooser(
        optind < argc ? argv[optind] : NULL,    // start_path (NULL = current folder)
        "Example - Choose Folder",              // title (WM)
        "Select a folder",                      // header_text (shown above the list)
        NULL,                                   // filter_ext (NULL = show all files)
        FC_MODE_DIR,                            // mode
        "[q/Esc]: Cancel [Enter/Click]: Open folder, \".\" chooses it"  // help_text
    );

    if (!path) {
        printf("No folder chosen.\n");
        return 1;
    }
    printf("Chosen folder: %s\n", path);
    free(path);
    return 0;
}
