#include "args.h"

namespace args
{
    void push(int& argc, const char**& argv)
    {
        argc--;
        argv++;
    }
}