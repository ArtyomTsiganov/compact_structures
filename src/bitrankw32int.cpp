#include "bitrankw32int.hpp"

/////////////
// Rank(B,i)//
/////////////
//_factor = 0  => s=W*lgn
//_factor = P  => s=W*P
// Is interesting to notice
// factor=2 => overhead 50%
// factor=3 => overhead 33%
// factor=4 => overhead 25%
// factor=20=> overhead 5%

bitRankW32Int *createBitRankW32Int(uint *bitarray, uint _n, char owner, uint _factor)
{
    bitRankW32Int *br = (bitRankW32Int *)malloc(sizeof(struct sbitRankW32Int));
    br->data = bitarray;
    br->owner = owner;
    br->n = _n;
    uint lgn = bits(br->n - 1);
    br->factor = _factor;
    if (_factor == 0)
        br->factor = lgn;
    else
        br->factor = _factor;
    br->b = 32;
    br->s = br->b * br->factor;
    br->integers = br->n / W;
    buildRank(br);
    return br;
}

void destroyBitRankW32Int(bitRankW32Int *br)
{
    free(br->Rs);
    if (br->owner)
        free(br->data);
    free(br);
}

// Metodo que realiza la busqueda d
void buildRank(bitRankW32Int *br)
{
    uint num_sblock = br->n / br->s;
    // Используем calloc, чтобы сразу занулить память
    br->Rs = (uint *)calloc(num_sblock + 1, sizeof(uint)); 
    
    uint current_rank = 0;
    uint data_idx = 0;
    
    for (uint j = 1; j <= num_sblock; j++)
    {
        for (uint k = 0; k < br->factor; k++)
        {
            if (data_idx <= br->integers)
            {
                current_rank += __builtin_popcount(br->data[data_idx++]);
            }
        }
        br->Rs[j] = current_rank;
    }
}


uint rank1(bitRankW32Int *br, uint i)
{
    uint a;
    if (i + 1 == 0)
        return 0;
    ++i;
    uint resp = br->Rs[i / br->s];
    uint aux = (i / br->s) * (br->factor);
    for (a = aux; a < i / W; a++)
        resp += __builtin_popcount(br->data[a]);
    resp += __builtin_popcount(br->data[i / W] & ((1 << (i & mask31)) - 1));
    return resp;
}

uint isBitSet(bitRankW32Int *br, uint i)
{
    if (i < 0)
    {
        return 0u;
    }
    return (1u << (i % W)) & br->data[i / W];
}

int save(bitRankW32Int *br, FILE *f)
{
    uint s, n;
    s = br->s;
    n = br->n;
    if (f == NULL)
        return 20;
    if (fwrite(&(n), sizeof(uint), 1, f) != 1)
        return 21;
    if (fwrite(&(br->factor), sizeof(uint), 1, f) != 1)
        return 21;
    if (fwrite(br->data, sizeof(uint), n / W + 1, f) != n / W + 1)
        return 21;
    if (fwrite(br->Rs, sizeof(uint), n / s + 1, f) != n / s + 1)
        return 21;
    return 0;
}

int load(bitRankW32Int *br, FILE *f)
{
    if (f == NULL)
        return 23;
    if (fread(&(br->n), sizeof(uint), 1, f) != 1)
        return 25;
    br->b = 32;
    uint b = br->b; // b is a word
    if (fread(&(br->factor), sizeof(uint), 1, f) != 1)
        return 25;
    br->s = b * br->factor;
    uint s = br->s;
    uint n = br->n;
    // uint aux=(n+1)%W;
    // if (aux != 0)
    //   integers = (n+1)/W+1;
    // else
    //   integers = (n+1)/W;
    br->integers = n / W;
    br->data = (uint *)malloc(sizeof(uint) * (n / W + 1));
    if (!br->data)
        return 1;
    if (fread(br->data, sizeof(uint), br->n / W + 1, f) != n / W + 1)
        return 25;
    br->owner = 1;
    br->Rs = (uint *)malloc(sizeof(uint) * (n / s + 1));
    if (!br->Rs)
        return 1;
    if (fread(br->Rs, sizeof(uint), n / s + 1, f) != n / s + 1)
        return 25;
    return 0;
}

bitRankW32Int *createBitRankW32IntFile(FILE *f, int *error)
{
    bitRankW32Int *br = (bitRankW32Int *)malloc(sizeof(struct sbitRankW32Int));
    *error = load(br, f);
    return br;
}

uint spaceRequirementInBits(bitRankW32Int *br)
{
    return (br->owner ? br->n : 0) + (br->n / br->s) * sizeof(uint) * 8 + sizeof(struct sbitRankW32Int) * 8;
}

uint lenght_in_bits(bitRankW32Int *br) { return br->n; };

uint prev(bitRankW32Int *br, uint start)
{
    // returns the position of the previous 1 bit before and including start.
    // tuned to 32 bit machine

    uint i = start >> 5;
    int offset = (start % W);
    uint answer = start;
    uint val = br->data[i] << (Wminusone - offset);

    if (!val)
    {
        val = br->data[--i];
        answer -= 1 + offset;
    }

    while (!val)
    {
        val = br->data[--i];
        answer -= W;
    }

    if (val) {
        answer -= __builtin_clz(val);
    }
    return answer;
}

uint select1(bitRankW32Int *br, uint x)
{
    return bselect(br, x);
}

uint bselect(bitRankW32Int *br, uint x)
{
    if (x == 0)
        return 0;
    // returns i such that x=rank(i) && rank(i-1)<x or n if that i not exist
    // first binary search over first level rank structure
    // then sequential search using popcount over a int
    // then sequential search using popcount over a char
    // then sequential search bit a bit

    // binary search over first level rank structure
    uint n = br->n;
    uint s = br->s;
    uint b = br->b;
    uint l = 0, r = n / s;
    uint integers = br->integers;
    uint factor = br->factor;
    uint mid = (l + r) / 2;
    uint rankmid = br->Rs[mid];
    while (l <= r)
    {
        if (rankmid < x)
            l = mid + 1;
        else
            r = mid - 1;
        mid = (l + r) / 2;
        rankmid = br->Rs[mid];
    }
    // sequential search using popcount over a int
    uint left;
    left = mid * factor;
    x -= rankmid;
    uint j = br->data[left];
    uint ones = __builtin_popcount(j);
    while (ones < x)
    {
        x -= ones;
        left++;
        if (left > integers)
            return n;
        j = br->data[left];
        ones = __builtin_popcount(j);
    }
    
    left = left * 32; 
    for (uint c = 1; c < x; c++) {
        j &= (j - 1); 
    }
    left += __builtin_ctz(j); 
    return left;
}

uint select0(bitRankW32Int *br, uint x)
{
    if (x == 0)
        return 0;

    uint n = br->n;
    uint s = br->s;
    uint factor = br->factor;
    uint integers = br->integers;
    uint l = 0, r = n / s;
    uint mid = (l + r) / 2;
    uint rankmid = mid * factor * W - (br->Rs)[mid];
    
    while (l <= r)
    {
        if (rankmid < x)
            l = mid + 1;
        else
            r = mid - 1;
        mid = (l + r) / 2;
        rankmid = mid * factor * W - (br->Rs)[mid];
    }
    

    uint left = mid * factor;
    x -= rankmid;
    uint j = br->data[left];
    uint zeros = W - __builtin_popcount(j);
    
    while (zeros < x)
    {
        x -= zeros;
        left++;
        if (left > integers)
            return n;
        j = br->data[left];
        zeros = W - __builtin_popcount(j);
    }
    
    
    left = left * 32;
    uint inv_j = ~j; 
    
    for (uint c = 1; c < x; c++) {
        inv_j &= (inv_j - 1); 
    }
    left += __builtin_ctz(inv_j);
    
    return left;
}