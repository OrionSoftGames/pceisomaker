#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned char IPL[] =
{
#include "ipl.h"
};

char Sign1[] = "PC Engine CD-ROM SYSTEM";
char Sign2[] = "Copyright HUDSON SOFT / NEC Home Electronics,Ltd.";

char hextabL[] = "0123456789abcdef";
char hextabH[] = "0123456789ABCDEF";

int	hextoi(char *s)
{
  int	ts, i, n, j, m;
  ts = strlen(s);
  for (n = 0, i = 0; i < ts; i++)
  {
    m = 0;
    for (j = 0; j < 16; j++) if (*s == hextabL[j]) m = j;
    for (j = 0; j < 16; j++) if (*s == hextabH[j]) m = j;
    n |= m << ((ts - i - 1) * 4);
    s++;
  }
  return (n);
}

int main(int argc, char *argv[])
{
  FILE *in, *out;
  unsigned char *buf;
  int size, i;

    printf("PCe ISO Maker v3 - by Orion_ [2007-2014]\n\n");

  if (argc > 12)
  {
    in = fopen(argv[1], "rb");
    if (!in) { printf("%s not found\n", argv[1]); return (1); }
    fseek(in, 0, SEEK_END);
    size = ftell(in);
    fseek(in, 0, SEEK_SET);
    buf = malloc(size + 0x1000);
    fread(&buf[0x1000], size, 1, in);
    fclose(in);

    out = fopen(argv[2], "wb");
    if (!out) { printf("can't create %s\n", argv[2]); return (1); }

	memset(buf, 0, 0x1000);	// Clear IPL zone
	memcpy(buf, IPL, sizeof(IPL));	// Copy IPL
	strcpy(&buf[0x820], Sign1);		// Copy IPL Sign1
	strcpy(&buf[0x838], Sign2);		// Copy IPL Sign2

    strncpy(&buf[0x86A], argv[12], 16);	// Game Name

    buf[0x800] = (atoi(argv[3]) >> 24) & 0xFF;	// High - SectorToLoadFrom
    buf[0x801] = (atoi(argv[3]) >> 16) & 0xFF;	// Mid
    buf[0x802] = atoi(argv[3]) & 0xFF;			// Low
    buf[0x803] = atoi(argv[4]);				// NSectorToLoad
    buf[0x804] = hextoi(argv[5]) & 0xFF;	// LoadAddressHex
    buf[0x805] = hextoi(argv[5]) >> 8;
    buf[0x806] = hextoi(argv[6]) & 0xFF;	// StartAddressHex
    buf[0x807] = hextoi(argv[6]) >> 8;
    buf[0x808] = atoi(argv[7]);	// MPRs
    buf[0x809] = atoi(argv[8]);
    buf[0x80A] = atoi(argv[9]);
    buf[0x80B] = atoi(argv[10]);
    buf[0x80C] = atoi(argv[11]);
    buf[0x80D] = 0x40;   // load mode (no gfx load, no adpcm load)

    fwrite(buf, 0x1000 + size, 1, out);

//    memset(buf, 0, 2048);
//    for (i = 0; i < 8*75; i++)  // iso padding
//      fwrite(buf, 2048, 1, out);

    fclose(out);
    free(buf);
  }
  else
  {
    printf("usage: pceisomaker rom.raw cdrom.iso SectorToLoadFrom NSectorToLoad LoadAddressHex StartAddressHex MPR2 MPR3 MPR4 MPR5 MPR6 \"Program Name (16 char max)\"\n\n");
  }
  return 0;
}
