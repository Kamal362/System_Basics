#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int n, i, keylen;
    unsigned char *key, *ek, *kp;
    unsigned char buf[64];

    if (argc != 2)
    {
        fprintf(stderr, "Usage: crypt key\n");
        exit(1);
    }
    key = argv[1];
    keylen = strlen(key);
    ek = key + keylen;
    kp = key;
    while (1)
    {
        n = read(0, buf, 64);
        if (n <= 0)
            break;
        for (i = 0; i < n; i++)
        {
            (*kp)++;
            buf[i] ^= *kp;
            kp++;
            if (kp >= ek)
                kp = key;
        }
        write(1, buf, n);
    }
}
