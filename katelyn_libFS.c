#include "katelyn_libFS.h"

//Global variables
FileEntry file_table[MAX_FILES];    // File table to track files
int file_count = 0;                 // The number of files in the system

//Create a new file
int fileCreate(const char *filename){

    //Check if the file already exists
    for (int i = 0; i < file_count; i++) {
        if (strcmp(file_table[i].filename, filename) == 0) {
            printf("Error: File '%s' already exists.\n", filename);
            return -1;
        }
    }

    //Create the file on the local disk
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error: Unable to create file '%s'.\n", filename);
        return -1;
    }
    fclose(file);

    //Add the file to the file table
    strcpy(file_table[file_count].filename, filename);
    file_table[file_count].size = 0;
    file_table[file_count].is_open = 0; //The file is closed
    file_count++;

    printf("File '%s' was created successfully.\n", filename);
    return 0;
}

//Open a file
int fileOpen(const char *filename){
    for (int i = 0; i < file_count; i++) {
        if (strcmp(file_table[i].filename, filename) == 0){
            if (file_table[i].is_open) {
                printf("Error: File '%s' is already open.\n", filename);
                return -1;
            }
            file_table[i].is_open = 1; //Mark the file as open
            printf("File '%s' was opened successfully.\n", filename);
            return i; //Return the file index
        }
    }

    printf("Error: File '%s' not found.\n", filename);
    return -1;
}

//Write data to a file
int fileWrite(int file_index, const char *data){

    //Check if the file is open
    if (!file_table[file_index].is_open){
        printf("Error: File '%s' is not open.\n", file_table[file_index].filename);
        return -1;
    }

    int data_size = strlen(data);

    //Write the data to the local file
    FILE *file = fopen(file_table[file_index].filename, "w");
    if (!file) {
        printf("Error: Unable to open file '%s' for writing.\n", file_table[file_index].filename);
        return -1;
    }
    fwrite(data, 1, data_size, file);
    fclose(file);

    file_table[file_index].size = data_size;
    printf("Data written to file '%s' successfully.\n", file_table[file_index].filename);
    return 0;
}

//Read data from a file
int fileRead(int file_index, char *buffer, int buffer_size){
    
    //Check if the file is open
    if (!file_table[file_index].is_open){
        printf("Error: File '%s' is not open.\n", file_table[file_index].filename);
        return -1;
    }

    //Open the file
    FILE *file = fopen(file_table[file_index].filename, "r");
    if(!file) {
        printf("Error: Unable to open file '%s' for reading.\n", file_table[file_index].filename);
        return -1;
    }

    //Read the data from the file
    while (fgets(buffer, buffer_size, file) != NULL){
        printf("%s", buffer);
    }

    fclose(file);
    return 0; 
}

//Close a file
int fileClose(int file_index){
    if(file_index == 1){
        file_index = 0;
        
    }
    return 0;
}

//Delete a file
int fileDelete(const char *filename){
    int deleted;
    deleted = remove(filename);

    if (deleted == 0){
        return 0;
    } else {
        return -1;
    }
}


