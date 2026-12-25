#include <libgen.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#define KEY_CHECK_COUNT 2048
#define FORCE_MOST_LIKELY 0

int valid_bytes[20] = {48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 65, 66, 67, 68, 69, 70, 83, 13, 10, 32};

int key[19];

int checkCt;
int tv;
int tb;
int to;

int ml;
int mlc;

int checkByte;

unsigned char *ScryBuffer;
unsigned char *OutBuffer;
		
char openPath[MAX_PATH];
char outPath[MAX_PATH];

int verifyValid(int byte) {
	int tt;
	for (tt = 0; ((valid_bytes[tt] != byte) && (tt < 20)); tt++);
	if (tt < 20) return 1;
	else return 0;
}

void StripExt(char * inStr) {
	int dp;
	for (dp = strlen(inStr); ((strncmp(inStr+dp, ".", 1)) && (dp > 0)); dp--);
	if (dp != 0) inStr[dp] = '\0';
}

int main(int argc, char *argv[]) {
	printf("scry2sre v2.0d - Floomatic Labs 2026\n");
	if (argc == 2) {
		if (strncmp(argv[1]+1, ":", 1)) {	// check if the inpath starts with a drive letter.
			DWORD dwRet;
			dwRet = GetCurrentDirectory(MAX_PATH, openPath);
			if (!dwRet) {
				printf("Current Working Directory not found, please give a global path, e.g. C:\\path\\to\\file.scry\n");
				exit(1);
			}
			strcpy(openPath, "\\");
		}
		
		strcpy(openPath, argv[1]);
		strcpy(outPath, openPath);
		StripExt(outPath);
		strcat(outPath, ".sre");
		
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
			printf("Key %02d / 18...", p);
			tv = 0;
			tb = 0;
			to = 0;
			ml = -1;
			mlc = 0;
			checkCt = min(floor((dataSize-p)/19), KEY_CHECK_COUNT);
			checkByte = 1;
			while (checkByte) {
				to = 0;
				while ((to < checkCt) && (tv <= 255)) {
					tb = (ScryBuffer[to*19+p] ^ tv);
					if (verifyValid(tb)) to += 1;
					else {
						if (to > mlc) {
							mlc = to;
							ml = tv;
						}
						//if (p == 16) {
						//	printf("0x%02x fail at 0x%08x (got 0x%02x from 0x%02x)\n", tv, to*19+p, ScryBuffer[to*19+p]^tv, ScryBuffer[to*19+p]);
						//}
						to = 0;
						tv += 1;
					}
				}
				checkByte = 0;
			}
			if (tv > 255) {
				//printf("Decryption failed!\nAre you sure the source file is an encrypted S-Record...? :o");
				if (!FORCE_MOST_LIKELY) {
					printf("Decryption failed!\nTried 0x%02x, failed at address 0x%08x (got 0x%02x from 0x%02x)", ml, mlc*19+p, ScryBuffer[mlc*19+p]^ml, ScryBuffer[mlc*19+p]);
					exit(1);
				} else {
					tv = ml;
					printf("NO EXACT MATCH! Most likely ");
				}
			}
			key[p] = tv;
			printf("0x%02x\n", tv);
		}
		
		for (int b = 0; b < dataSize; b++) 
			OutBuffer[b] = (ScryBuffer[b] ^ key[b%19]);
		
		FILE * outPtr = fopen(outPath, "wb");
		fwrite(OutBuffer, 1, dataSize, outPtr);
		fclose(outPtr);
		printf("DONE!!! Enjoy :3");
		
	} else printf("\nInvalid Arguments.\nFeed me one of them scaaaarys!\n\nCommand Example: scry2sre E730.scry\n\n");
}