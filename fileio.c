#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "fileio.h"

int writeFile(FILE* filePtr, BYTE* data, int fileSize)
{
	int iErr = 0;
	int iNumWrites = 0;
	iNumWrites = fwrite((void*)data, fileSize, 1, filePtr);
	iErr = (iNumWrites == 0) ? iErr : ferror(filePtr);
	return iErr;
}

FILE* openFile(const char* fileName, const char* fileMode)
{
	FILE* filePtr = NULL;
	if ((filePtr = fopen(fileName, fileMode)) != NULL)
	{
		printf("File opened: %s in mode %s\n", fileName, fileMode);
	}
	else
	{
		printf("File failed to open: %s in mode %s\n", fileName, fileMode);
	}
	return filePtr;
}


int readFile(FILE* filePtr, BYTE** data, int* fileSize)
{
	int iErr = 0;
	int iNumReads = 0;
	BYTE* tempData = NULL;
	*fileSize = getFileLength(filePtr);
	tempData = (BYTE*)malloc(*fileSize * sizeof(BYTE));
	if (tempData)
	{
		iNumReads = fread((void*)tempData, *fileSize, 1, filePtr);
		if (iNumReads != 0) *data = tempData;
		else
		{
			free(tempData);
			tempData = NULL;
			iErr = ferror(filePtr);
		}
	}
	return iErr;
}


int getFileLength(FILE* fp)
{
	int sz = 0;
	fseek(fp, 0, SEEK_END);
	sz = ftell(fp);//ftell returns a value based on position, and a -1 if it fails
	fseek(fp, 0, SEEK_SET);
	return sz;
}
