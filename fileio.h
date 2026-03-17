#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>

typedef unsigned char BYTE;
/*
GetfileLength
purpose: this returns the length of a file
Parameter: A file pointer to measure the length of
    //Question: does my pointer change position, if so does it reset? Yes it does and it does reset
    // do i handle error, what happens if i pass in a NULL pointer?  NO
    //what happens if i pass an illegal address
    does the size of the file matter?this function determines that
Return: Int - length of the file in bytes
    // 4bytes big, 7 bits of storage for the number, it has a reserved bit for sign
    //this gets about 2billion possible value
    //based on return type, signed int, it may have errors about 2GB files.
   //0> this is a positive int, representing the size
   //0 we measure 0 length but it loaded
   // 0< we klnow this is a possible return type but not if it's used
   // if we do not use negatives, then the return type is insuffient
   //if it does, they mean something
*/

int getFileLength(FILE* filePtr);

FILE* openFile(const char* fileName, const char* fileMode);

int readFile(FILE* filePtr, BYTE** data, int* fileSize);


int writeFile(FILE* filePtr, BYTE* data, int fileSize);

#endif
int getFileLength(FILE* fp)
{
    int sz = 0;//this is a variable that will hold the size of the file
    fseek(fp, 0, SEEK_END);//this will move the pointer to the end of the file
    sz = ftell(fp);//ftell returns a value based on position, and a -1 if it fails
    fseek(fp, 0, SEEK_SET);//this will move the pointer back to the beginning of the file
    return sz;///this will return the size of the file
}
