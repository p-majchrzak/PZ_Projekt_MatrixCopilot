#include "matrix.h"

int main()
{
    matrix empty;
    matrix allocated(2);

    int values[] = {1, 2, 3, 4};
    matrix initialized(2, values);

    return 0;
}
