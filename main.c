#include <stdlib.h>
#include "agrupamento_anagramas.h"


int main(int argc, char **argv)
{
    char *entrada[] = {"eat", "tea", "tan", "ate", "nat", "bat"};
    int n = 6;

    agrupar_anagramas(n, entrada);
    
    return EXIT_SUCCESS;
}
