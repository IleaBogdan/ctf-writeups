#include<iostream>
#include"defs.h"
void xor_first_with_last(char c[],int len,char xr){
    for(int i=0;i<len;++i){
        c[i]^=xr;
    }
}
void print_as_chr(char c[],int len){
    for(int i=0;i<len;++i){
        std::cout<<c[i];
    }
    std::cout<<std::endl;
}

int read_from_file(const char *a1, void **a2){
  FILE *stream; // [rsp+20h] [rbp-10h]
  long long size; // [rsp+28h] [rbp-8h]

  stream = fopen(a1, "rb");
  fseek(stream, 0, 2);
  size = ftell(stream);
  rewind(stream);
  *a2 = malloc(size);
  fread(*a2, 1u, size, stream);
  fclose(stream);
  return (int)size;
}
void sub_156A(char*from,int len){
    void*s2;
    int enclen = read_from_file("flag.enc", &s2);
    char v16[520];
    for(int i=0;i<256;++i){
        v16[i+256]=i;
        v16[i]=from[i%len];
    }
    long long v5=0;
    int v10=0;
    char v8=0;
    for(int j=0;j<256;++j){
        v5=v10+(unsigned char)v16[j+256]+(unsigned char)v16[j];
        v10=(unsigned char)(v5 & 0xFF);
        v8=v16[v10+256];
        v16[v10+256]=v16[j+256];
        v16[j+256]=v8;
    }
    int v11=0;
    char v9;
    int v12=0;
    long long v6;
    for (int k = 0; enclen > k; ++k )
    {
        v12 = (v12 + 1) % 256;
        v6 = (unsigned __int8)v16[v12 + 256] + v11;
        v11 = (unsigned __int8)(v6 & 0xFF);
        v9 = v16[v11 + 256];
        v16[v11 + 256] = v16[v12 + 256];
        v16[v12 + 256] = v9;
        ((char*)s2)[k] ^= v16[(unsigned __int8)(v16[v12 + 256] + v16[v11 + 256]) + 256];
    }
    print_as_chr((char*)s2, enclen);
}
signed main(){
    unsigned long long v9[4];
    v9[0]=0x2413382B730B3274LL;
    v9[1]=0x081204763718320ALL;
    v9[2]=0x2B2A1B2316731A2FLL;
    v9[3]=0x01177A723A067B30LL;
    long long v6=32;
    xor_first_with_last((char*)v9,v6,'B');
    sub_156A((char*)v9,v6);
    return 0;
}