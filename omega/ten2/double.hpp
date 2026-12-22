D numer[1024][1024];
long long matched=0;
bool excludes(){
   alignas(64) unsigned char matrix[14][64]{};
   int t=0;
   for(int a=0;a<10;a++)for(int b=0;b<=a;b++){
      D d=numer[cut[b]][cut[a]];
      for(int i=0;i<14;i++)matrix[i][t]=((unsigned char*)&d)[i];
      t++;
   }
   for(int i=0;i<14;i++)for(int j=0;j<nhi;j++)matrix[i][t+j]=(u[i]>>j)&1;
   __m512i H[105];
   int n=0;
   for(int i=0;i<14;i++)for(int j=0;j<=i;j++){
      __m512i h=_mm512_add_epi8(_mm512_load_si512(matrix[i]),_mm512_load_si512(matrix[j]));
      for(int k=0;k<n;k++){
         auto less=_mm512_cmplt_epu8_mask(H[k],h);
         auto more=_mm512_cmpgt_epu8_mask(H[k],h);
         if((less==0)!=(more==0))return true;
      }
      H[n++]=h;
   }
   return false;
}
