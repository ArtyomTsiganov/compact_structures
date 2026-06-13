#include "basic.hpp"




typedef struct sbitRankW32Int{
    unsigned int *data;
    char owner;
    unsigned int integers;
    unsigned int factor,b,s;
    unsigned int *Rs;  	//superblock array
    unsigned int n;                  
} bitRankW32Int;


                                 
uint buildRankSub(bitRankW32Int * br,uint ini,uint fin); //внутреннее использование для построения индекса ранжирования
void buildRank(bitRankW32Int * br);            //создать индекс для ранга

bitRankW32Int * createBitRankW32Int(uint *bitarray, uint n, char owner, uint factor);
void destroyBitRankW32Int(bitRankW32Int * br);  //destructor
uint isBitSet(bitRankW32Int * br, uint i);
uint rank1(bitRankW32Int * br, uint i);           //level 1 bin, level 2 sec-pop, level 3 sec-bit
uint lenght_in_bits(bitRankW32Int * br);
uint prev(bitRankW32Int * br, uint start);       // gives the largest index i<=start such that IsBitSet(i)=true
uint bselect(bitRankW32Int * br, uint x);        // gives the position of the x:th 1.
uint select0(bitRankW32Int * br, uint x);        // gives the position of the x:th 0.
uint select1(bitRankW32Int * br, uint x);        // gives the position of the x:th 1.
uint spaceRequirementInBits(bitRankW32Int * br);


/*работа с файлами с загрузкой сохранением*/
int save(bitRankW32Int * br, FILE *f);
int load(bitRankW32Int * br, FILE *f);
bitRankW32Int * createBitRankW32IntFile(FILE *f, int *error);
