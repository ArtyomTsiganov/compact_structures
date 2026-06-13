#ifndef BASICSINCLUDED
#define BASICSINCLUDED

#include <sys/types.h>
#include <sys/resource.h>
#include <sys/times.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>


#define mask31 0x0000001F

/*#define max(x,y) ((x)>(y)?(x):(y))
#define min(x,y) ((x)<(y)?(x):(y))
*/
/*numero de bits del entero de la maquina*/
#define W 32
/* W-1 */
#define Wminusone 31
/*numero de bits del entero de la maquina*/
#define WW 64
/*bits para hacer la mascara para contar mas rapido*/
#define bitsM 8
/*bytes que hacen una palabra */
#define BW 4
#ifndef uchar
#define uchar unsigned char
#endif
#ifndef uint
#define uint unsigned int
#endif
#ifndef ulong
#define ulong unsigned long
#endif
#define size_uchar 256

/* reads bit p from e */
#define bitget(e, p) ((((e)[(p) / W] >> ((p) % W))) & 1)
/* sets bit p in e */
#define bitset(e, p) ((e)[(p) / W] |= (1 << ((p) % W)))
/* cleans bit p in e */
#define bitclean(e, p) ((e)[(p) / W] &= ~(1 << ((p) % W)))

/* numero de enteros necesarios para representar e elementos de largo n */
#define enteros(e, n) ((e) * (n)) / W + (((e) * (n)) % W > 0)


/* bits needed to represent a number between 0 and n */
uint bits(uint n);

uint GetField(uint *A, uint len, uint index);
void SetField(uint *A, uint len, uint index, uint x);

uint GetVarField(uint *A, uint ini, uint fin);

void SetVarField(uint *A, uint ini, uint fin, uint x);

unsigned GetFieldW32(uint *A, uint index);

void SetField32(uint *A, uint index, uint x);

unsigned GetFieldW16(uint *A, uint index);
unsigned GetFieldW4(uint *A, uint index);

uint popcount(int x);

uint popcount16(int x);

uint popcount8(int x);
#endif