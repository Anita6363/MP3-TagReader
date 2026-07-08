/* =============================================================================
 *  Project : MP3 Tag Reader and Editor
 *  Title   : MP3 Metadata Reader and Editor using ID3v2 Tags
 *  Author  : Anita Moodur
 *  Date    : 07-July-2026
 *
 *  Overview:
 *    The MP3 Tag Reader and Editor is a command-line application developed
 *    in C to read and modify metadata stored in MP3 files using the ID3v2
 *    tag format. The application extracts information such as title,
 *    artist, album, year, genre, and comments directly from the MP3 file
 *    without affecting the audio data.
 *
 *  Supported Operations:
 *      - View MP3 Tags (-v)
 *      - Edit Title    (-t)
 *      - Edit Artist   (-A)
 *      - Edit Album    (-a)
 *      - Edit Year     (-y)
 *      - Edit Genre    (-m)
 *      - Edit Comment  (-c)
 *      - Display Help  (-h)
 *
 *  Features:
 *      - Reads ID3v2 metadata from MP3 files.
 *      - Displays all supported tag information.
 *      - Allows editing of individual metadata fields.
 *      - Creates a temporary file while updating tags to preserve data.
 *      - Performs file validation before reading or editing.
 *      - Supports command-line arguments for different operations.
 *
 *  File Handling:
 *      - Reads MP3 files in binary mode.
 *      - Parses ID3v2 frame headers.
 *      - Extracts frame ID, frame size, flags, and frame data.
 *      - Updates the selected frame with new data.
 *      - Copies remaining audio data without modification.
 *      - Replaces the original file after successful editing.
 *
 *  Internal Logic:
 *      - Validate command-line arguments.
 *      - Verify ID3v2 header.
 *      - Read each frame sequentially.
 *      - Compare frame IDs with the requested tag.
 *      - Display or modify frame contents.
 *      - Write updated data into a temporary file.
 *      - Replace the original MP3 file after successful completion.
 *
 *  Usage:
 *      ./mp3tag -v <mp3_file>
 *      ./mp3tag -e <option> <new_value> <mp3_file>
 *      ./mp3tag -h
 *
 *  Examples:
 *      ./mp3tag -v sample.mp3
 *      ./mp3tag -e -t "My Song" sample.mp3
 *      ./mp3tag -e -A "Arijit Singh" sample.mp3
 *      ./mp3tag -e -a "Album Name" sample.mp3
 *      ./mp3tag -e -y "2026" sample.mp3
 *      ./mp3tag -e -m "Melody" sample.mp3
 *      ./mp3tag -e -c "Favourite Song" sample.mp3
 *      ./mp3tag -h
 *
 *  Notes:
 *      - Supports MP3 files containing ID3v2 tags.
 *      - File existence is verified before processing.
 *      - Invalid command-line options are handled gracefully.
 *      - Binary file operations are used to preserve audio data.
 *      - The audio content remains unchanged while only metadata is modified.
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "view.h"
#include "edit.h"
char *get_frame_id(char *option)
{
    if(strcmp(option, "-t") == 0)
        return "TIT2";

    else if(strcmp(option, "-A") == 0)
        return "TPE1";

    else if(strcmp(option, "-a") == 0)
        return "TALB";

    else if(strcmp(option, "-y") == 0)
        return "TYER";

    else if(strcmp(option, "-m") == 0)
        return "TCON";

    else if(strcmp(option, "-c") == 0)
        return "COMM";

    return NULL;
}
void display_help(void)
{
    printf("---------------------------------------------------------\n");
    printf("          MP3 TAG READER AND EDITOR FOR ID3v2\n");
    printf("---------------------------------------------------------\n\n");

    printf("VIEW TAGS:\n");
    printf("  ./a.out -v <mp3_file>\n\n");

    printf("Example:\n");
    printf("  ./a.out -v sample.mp3\n\n");

    printf("EDIT TAGS:\n");
    printf("  ./a.out -e <option> <new_value> <mp3_file>\n\n");

    printf("Available Edit Options:\n");
    printf("-------------------------------------------------\n");
    printf(" Option      Tag ID      Description\n");
    printf("-------------------------------------------------\n");
    printf("   -t        TIT2        Title\n");
    printf("   -A        TPE1        Artist\n");
    printf("   -a        TALB        Album\n");
    printf("   -y        TYER        Year\n");
    printf("   -m        TCON        Music\n");
    printf("   -c        COMM        Comment\n");
    printf("-------------------------------------------------\n\n");
}

int main(int argc, char *argv[])
{
    FILE *fp;

   
    if (argc < 2)
    {
        printf("Insufficient arguments!\n\n");
        display_help();
        return 1;
    }

    
    if (strcmp(argv[1], "-h") == 0)
    {
        display_help();
        return 0;
    }

   
    else if (strcmp(argv[1], "-v") == 0)
    {
        if (argc != 3)
        {
            printf("Usage:\n");
            printf("./mp3tag -v <mp3_file>\n");
            return 1;
        }

        fp = fopen(argv[2], "rb");

        if (fp == NULL)
        {
            printf("Error: Unable to open %s\n", argv[2]);
            return 1;
        }

        view_tags(fp);

        fclose(fp);
    }

    
    else if (strcmp(argv[1], "-e") == 0)
    {
        if (argc != 5)
        {
            printf("Usage:\n");
            printf("./mp3tag -e <option> <new_value> <mp3_file>\n");
            return 1;
        }

        char *frame_id = get_frame_id(argv[2]);

        if (frame_id == NULL)
        {
            printf("Invalid edit option!\n");
            display_help();
            return 1;
        }

        fp = fopen(argv[4], "rb+");

        if (fp == NULL)
        {
            printf("Error: Unable to open %s\n", argv[4]);
            return 1;
        }

        edit_tag(fp, frame_id, argv[3],argv[4]);

        fclose(fp);
    }

    
    else
    {
        printf("Invalid option!\n\n");
        display_help();
        return 1;
    }

    return 0;
}