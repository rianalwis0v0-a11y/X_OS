#include <stddef.h>

void *memcpy(void *d,const void *s,size_t n)
{
    unsigned char *dd=d;
    const unsigned char *ss=s;

    while(n--)
        *dd++=*ss++;

    return d;
}

int strcmp(const char *a,const char *b)
{
    while(*a && *a==*b)
    {
        a++;
        b++;
    }

    return (unsigned char)*a-(unsigned char)*b;
}

char *strncpy(char *d,const char *s,size_t n)
{
    size_t i;

    for(i=0;i<n && s[i];i++)
        d[i]=s[i];

    while(i<n)
        d[i++]=0;

    return d;
}
