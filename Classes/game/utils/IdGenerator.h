#ifndef ID_GENERATOR_H
#define ID_GENERATOR_H

class IdGenerator
{
public:
    static int next()
    {
        static int s_counter = 1;
        return s_counter++;
    }
};

#endif
