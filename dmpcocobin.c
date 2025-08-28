/*
*  dmpbin.c
*    Dump the contents of a Coco .bin file
*    EJJaquay 8/22/2025
*/

#include <stdio.h>
#include <ctype.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

// Find lessor of two sizes
#define MIN(n1,n2) ((n1) > (n2) ? (n2) : (n1))

// number of bytes dumped per line
#define LSIZ 16

// input buffer must fit complete lines
#define BSIZ (LSIZ * 32)
static unsigned char InBuf[BSIZ];

// flags to control output
int Xflag=1;  // Display hex dump
int Aflag=1;  // Display ascii dump

// Open a binary file
int openbin(char* file)
{
	int fd;
#ifdef _WIN32
	fd = _open(file,_O_RDONLY|_O_BINARY);
#else
	fd = open(file,O_RDONLY);
#endif
	if (fd == -1) {
		perror(file);
		exit(1);
	}
	return fd;
}

// Fill input buffer from the Coco binary
int fetch(int fd, int siz)
{
#ifdef _WIN32
	int cnt = _read(fd,InBuf,siz);
#else
	int cnt = read(fd,InBuf,siz);
#endif
	if (cnt != siz) {
		if (cnt < 0)
			perror("Read error");
	 	else
			fprintf(stderr,"Unexpected EOF\n");
		exit(1);
	}
	return cnt;
}

// Hex dump segment 
void dumpseg(int fd, int seglen)
{
	if (Aflag||Xflag) {
		int segndx = 0;
		// loop loading chunks
		while (segndx < seglen) {
			// load buffer with segment chunk
			int bufndx = 0;
			int bufsiz = MIN(BSIZ,seglen-segndx);
			fetch(fd,bufsiz);
			// loop dumping lines
			while (bufndx < bufsiz) {
				char ascii[LSIZ+1] = {0};
				printf("%04x ",segndx+bufndx);
				for (int i=0; i<LSIZ; i++) {
					if (bufndx < bufsiz) {
						unsigned char c = InBuf[bufndx++];
						ascii[i] = isprint(c) ? c : '.';
						if (Xflag) printf("%02x ",c);
					} else {
						if (Xflag) printf("   ");
					}
				}
				if (Aflag) printf("%s",ascii);
				printf("\n");
			}
			// next chunk
			segndx += bufsiz;
		}
	} else {
		// skip over the segment
#ifdef _WIN32
		_lseek(fd,seglen,SEEK_CUR);
#else
		lseek(fd,seglen,SEEK_CUR);
#endif
	}
}

void main (int argc, char* argv[])
{
	// Get options
	int fd = 0;  //Default read stdin
	for (int i=1; i< argc; i++) {
		if (strcmp(argv[i],"-x")==0) {
			Xflag = 0;
		} else if (strcmp(argv[i],"-a")==0) {
			Aflag = 0;
		} else if ((*argv[i]!='-') && (fd==0)) {
			fd = openbin(argv[i]);
		} else {
			fprintf(stderr,"Usage: %s [-a|-x] [file]\n",argv[0]);
			exit(1);
		}
	}

	// loop dumping possibly multiple segments
	while (1) {
		// fetch and parse header
		fetch(fd,5);
		int slen = (InBuf[1]<<8) + InBuf[2]; // segment length
		int addr = (InBuf[3]<<8) + InBuf[4]; // load or exec address
		switch (InBuf[0]) {                  // header type
		case 0:
			printf("Load $%04x size $%04x\n",addr,slen);
			break;
		case 0xFF:
			if (slen == 0) {
				printf("Exec $%04x\n",addr);
				exit(0);  // Exit success
			}
		default:
			fprintf(stderr,"Invalid Coco bin header\n");
			exit(1);
		}
		// dump the segment
		dumpseg(fd, slen);
	}
}
