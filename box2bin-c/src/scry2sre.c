#include <libgen.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#define KEY_CHECK_COUNT 2048

int valid_bytes[19] = {48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 65, 66, 67, 68, 69, 70, 83, 13, 10};

int key[19];

int bofsRange;
int tv;
int tb;
int to;

int checkByte;


int verifyValid(int byte) {
	int match = 0;
	int tt = 0;
	int verify = 1;
	while (verify) {
		if (valid_bytes[tt] == byte) {
			verify = 0;
			match = 1;
		}
		else if (tt >= 19) {
			verify = 0;
			match = 0;
		} else tt ++;
	}
	return match;
}

void StripExt(char * inStr) {
	int check = 1;
	int dp = strlen(inStr);
	while (check) {
		if (!strncmp(inStr+dp, ".", 1) || dp == 0) {
			check = 0;
		} else dp --;
	}
	if (dp != 0)
		inStr[dp] = '\0';
}
		

int main(int argc, char *argv[]) {
	printf("scry2sre v2.0c - Floomatic Labs 2026\n");
	if (argc == 2) {
		unsigned char *ScryBuffer;
		unsigned char *OutBuffer;
		
		char openPath[MAX_PATH];
		char outPath[MAX_PATH];
		
		char origFile[MAX_PATH];
		char outFile[MAX_PATH];
		
		if (strncmp(argv[1]+1, ":", 1)) {	// check if the inpath starts with a drive letter.
			DWORD dwRet;
		
			dwRet = GetCurrentDirectory(MAX_PATH, openPath);
			if (dwRet == 0) {
				printf("Current Working Directory not found, please give a global path, e.g. C:\\path\\to\\file.scry\n");
				exit(1);
			}
			
			strcpy(origFile, argv[1]);					// origFile: input file from argv
			strcpy(outFile, origFile);					// use origFile as basis for outFile.
			StripExt(outFile);							// remove original file extension...
			strcat(outFile, ".sre");					// and replace with .sre, voila
			
			strcpy(outPath, openPath);					// outPath starts with openPath, in this case, cwd.
			strcat(outPath, "\\");						// we need a backslash
			strcat(outPath, outFile);					// final result: outPath = cwd \ outFile
		
			strcat(openPath, "\\");						// use cwd string as open path as we don't need it any more
			strcat(openPath, origFile);					// final result: openPath = cwd \ origFile
		} else {
			strcpy(openPath, argv[1]);					// use argv path as openPath, since already specified.
			strcpy(outPath, argv[1]);					// ditto for outPath.
			StripExt(outPath);							// remove original file exte... okay we get it lol
			strcat(outPath, ".sre");
		}
		
		
		FILE * scryPtr = fopen(openPath, "rb");
		if (scryPtr == NULL) {
			printf("Infile not found!\n");
			exit(1);
		} else {
			printf("Infile:  %s\n", openPath);
			printf("Outfile: %s\n", outPath);
		}
		fseek(scryPtr, 0L, SEEK_END);
		int dataSize = ftell(scryPtr);
		rewind(scryPtr);
		ScryBuffer=malloc(dataSize);
		OutBuffer=malloc(dataSize);
		fread(ScryBuffer, 1, dataSize, scryPtr);
		fclose(scryPtr);
		
		printf("Size:    %d\n", dataSize);
		
		// things!!! NOW!!!
		
		for (int p = 0; p < 19; p++) {
			printf("Deciphering key %d of 19...", p+1);
			tv = 0;
			tb = 0;
			to = 0;
			bofsRange = min(floor((dataSize-p)/19), KEY_CHECK_COUNT);
			checkByte = 1;
			while (checkByte) {
				to = 0;
				while ((to < bofsRange) && (tv <= 255)) {
					tb = (ScryBuffer[to*19+p] ^ tv);
					if (verifyValid(tb)) to += 1;
					else {
						to = 0;
						tv += 1;
					}
				}
				checkByte = 0;
			}
			if (tv > 255) {
				printf("Decryption failed!\nAre you sure the source file is an encrypted S-Record...? :o");
				exit(1);
			}
			key[p] = tv;
			printf("%d\n", tv);
		}
		
		for (int b = 0; b < dataSize; b++) {
			OutBuffer[b] = (ScryBuffer[b] ^ key[b%19]);
		}
		
		
		FILE * outPtr = fopen(outPath, "wb");
		fwrite(OutBuffer, 1, dataSize, outPtr);
		fclose(outPtr);
		printf("DONE!!! Enjoy :3");
		
	} else printf("\nInvalid Arguments.\nFeed me one of them scaaaarys!\n\nCommand Example: scry2sre E730.scry\n\n");
}