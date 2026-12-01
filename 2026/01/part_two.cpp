#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>

struct Result
{
    int code;
    int value;
};

Result parse_number_from_file(std::ifstream &file)
{
    // Parse text file per character and return an integer per line;
    // if iterator reaches end of file, return error code with dummy value.
    char c{'0'};
    int m{0};
    while (file.get(c))
    {
        int n{0};
        if (c == '0')
        {
            n = 0;
        }
        else if (c == '1')
        {
            n = 1;
        }
        else if (c == '2')
        {
            n = 2;
        }
        else if (c == '3')
        {
            n = 3;
        }
        else if (c == '4')
        {
            n = 4;
        }
        else if (c == '5')
        {
            n = 5;
        }
        else if (c == '6')
        {
            n = 6;
        }
        else if (c == '7')
        {
            n = 7;
        }
        else if (c == '8')
        {
            n = 8;
        }
        else if (c == '9')
        {
            n = 9;
        }
        else
        {
            break;
        }
        m *= 10;
        m += n;
    }
    if ((file.peek() == EOF) &&
        (m == 0))
    {
        return {-1, 0};
    }
    return {0, m};
}

int main(int argc, char *argv[])
{
    std::ifstream input_file = std::ifstream("input.txt");
    std::map<int, int> counter;
    Result r;
    while (true)
    {
        r = parse_number_from_file(input_file);
        if (r.code)
        {
            break;
        }
        if (counter.count(r.value))
        {
            counter[r.value] += 1;
        }
        else
        {
            counter[r.value] = 1;
        }
    }

    long result_max = 1;
    long result_min = 1;
    for (int i{1}; i <= 3; i++)
    {
        int value_min;
        int value_max;
        int min = INT32_MAX;
        int max = 0;
        for (std::map<int, int>::iterator it = counter.begin();
             it != counter.end();
             it++)
        {
            if (it->second > max)
            {
                max = it->second;
                value_max = it->first;
            }
            if (it->second < min)
            {
                min = it->second;
                value_min = it->first;
            }
        }

        std::cout << i << ") " << value_min << " {" << min << " counted}" << std::endl;
        counter.erase(value_min);
        result_min *= value_min;
        std::cout << i << ") " << value_max << " {" << max << " counted}" << std::endl;
        counter.erase(value_max);
        result_max *= value_max;
    }

    std::cout << "Min. result: " << result_min << std::endl;
    std::cout << "Max. result: " << result_max << std::endl;
    return 0;
}