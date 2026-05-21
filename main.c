#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>

unsigned char key[32] = {
    0x4F, 0x8D, 0x3E, 0xA1, 0x7C, 0xF2, 0x1B, 0x6E, 0x9A, 0x5D, 0x0B, 0xE4, 0x27, 0xC9, 0x53, 0x1F, 0xAA, 0x88, 0xD2, 0x47, 0x61, 0xBE, 0x90, 0xC5, 0x33, 0x7A, 0xEB, 0x14, 0x06, 0xDF, 0x82, 0x5};

unsigned char key_filename[32];

void read_file(char *filename, unsigned char *ptr, size_t block_size)
{
    FILE *fh = fopen(filename, "rb");
    if (fh != NULL && ptr != NULL)
    {
        fread(ptr, block_size, 1, fh);
        fclose(fh);
    }
}

void write_file(char *filename, unsigned char *ptr, size_t block_size)
{
    FILE *fh = fopen(filename, "wb");
    if (fh != NULL && ptr != NULL)
    {
        fwrite(ptr, block_size, 1, fh);
        fclose(fh);
    }
}

long long get_file_size(char *filename)
{
    struct stat st;
    if (stat(filename, &st) == 0)
    {
        return st.st_size;
    }
    return -1;
}

int main(int argc, char *argv[])
{

    int mode = 0;
    char input_path[256];
    char *output_filename = NULL;

    if (argc == 2)
    {
        if (strlen(argv[1]) == 64)
        {
            mode = 2;
            snprintf(input_path, sizeof(input_path), "%.2s/%s", argv[1], argv[1] + 2);
            printf("mode 2\n");
        }
        else
        {
            printf("mode 1\n");

            mode = 1;
            snprintf(input_path, sizeof(input_path), "%s", argv[1]);
        }
    }
    else if (argc == 4 && strcmp(argv[1], "-f") == 0)
    {
        printf("mode 3\n");

        mode = 3;
        snprintf(input_path, sizeof(input_path), "%.2s/%s", argv[2], argv[2] + 2);
        output_filename = argv[3];
    }
    else
    {
        printf("Invalid arguments.\n");
        return 1;
    }

    // ./exe file.txt (first operation just encrypt the file)
    // ./exe 67AF.... (load the encrypted file and decrypted then display it)
    // ./exe -f 67AF.... result.txt(load the encrypted file and decrypted then save it)

    long long file_size = get_file_size(input_path);
    if (file_size <= 0)
        return 1;

    unsigned char *base_ptr = malloc(file_size);
    read_file(input_path, base_ptr, file_size);

    unsigned char *moving_ptr = base_ptr;
    int bytes_processed = 0;

    for (int i = 0; i < file_size; i++)
    {
        for (int j = 0; j < 32; j++)
        {
            if (bytes_processed >= file_size)
                break;
            *(moving_ptr) = *(moving_ptr) ^ key[j];
            key_filename[j] = *(moving_ptr) ^ key[j];
            moving_ptr++;
            bytes_processed++;
        }
    }

    if (mode == 1)
    {
        char dir_name[3];
        snprintf(dir_name, sizeof(dir_name), "%02x", key_filename[0]);

        mkdir(dir_name, 0755);

        char file_name[63];
        for (int i = 1; i < 32; i++)
        {
            snprintf(&file_name[(i - 1) * 2], 3, "%02x", key_filename[i]);
        }

        char full_path[256];
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_name, file_name);

        write_file(full_path, base_ptr, file_size);
        free(base_ptr);
    } else if (mode == 2){
        fwrite(base_ptr, 1, file_size, stdout);
    } else {
        write_file(output_filename,base_ptr, file_size);
    }

    return 0;
}