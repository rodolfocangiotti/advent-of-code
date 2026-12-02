#include <fstream>
#include <iostream>
#include <map>
#include <string>

struct Segment
{
    char start;
    char end;
};

// std::map needs objects which are comparable;
// the following struct defines the object function to be used for comparison
// (mention it in the template arguments)
struct SegmentComparator
{
    bool operator()(const Segment &lhs, const Segment &rhs) const
    {
        bool result = (lhs.start < rhs.start) ||
                      (!(rhs.start < lhs.start) && (lhs.end < rhs.end));
        return result;
    }
};

const std::string PATTERN{"roygbv"};

std::map<Segment, int, SegmentComparator> define_distances()
{
    std::map<Segment, int, SegmentComparator> result;
    for (int i{0}; i < PATTERN.size(); i++)
    {
        for (int j{0}; j < PATTERN.size(); j++)
        {
            char start = PATTERN[i];
            char end = PATTERN[j];
            int distance = j - i;
            if (distance <= 0)
            {
                distance = PATTERN.size() + distance;
            };
            Segment segment{start, end};
            result.insert({segment, distance});
#ifdef DEBUG
            std::cout << "[DEBUG] " << start << ", " << end << ": " << distance << std::endl;
#endif
        }
    }
    return result;
}

std::string read_program()
{
    std::ifstream input_file("input.txt");
    std::string result;
    char c;
#ifdef DEBUG
    int debug = 0;
#endif
    while (true)
    {
        input_file.get(c);
        result.push_back(c);
        if ((input_file.peek() == EOF) ||
            (input_file.peek() == '\n'))
        {
            break;
        }
#ifdef DEBUG
        std::cout << "[DEBUG] Instruction " << ++debug << " parsed." << std::endl;
#endif
    }
    return result;
}

std::string optimize_program(std::string &program)
{
    std::map<char, int> operation_counter;
    for (std::string::iterator it = program.begin(); it != program.end(); it++)
    {
        char c = *it;
        if (operation_counter.count(c))
        {
            operation_counter[c] += 1;
        }
        else
        {
            operation_counter[c] = 1;
        }
    }
    std::string result;
    // Start with first operation...
    char op = PATTERN[0];
    int m = operation_counter[op];
    for (int n{0}; n < m; n++)
    {
        result.push_back(op);
    }
    // Then continue backward in the pattern...
    for (int i = PATTERN.size() - 1; i > 0; i--)
    {
        op = PATTERN[i];
        m = operation_counter[op];
        for (int n{0}; n < m; n++)
        {
            result.push_back(op);
        }
    }
    return result;
}

unsigned int compute_program_distance(std::string &program,
                                      std::map<Segment, int, SegmentComparator> &distances)
{
    // Consider that the first instruction should be interpreted as starting from 'r'...
    char start = 'r';
    char end = program[0];
    Segment segment{start, end};
    unsigned int result = distances.at(segment);
#ifdef DEBUG
    std::cout << "Step 0: from " << start << " to " << end << std::endl;
    std::cout << '\t' << "distance: " << result << std::endl;
    std::cout << std::endl;
#endif
    for (int i{1}; i < program.size(); i++)
    {
        start = program[i - 1];
        end = program[i];
        segment = {start, end};
        int distance = distances.at(segment);
#ifdef DEBUG
        std::cout << "Step " << i << ": from " << start << " to " << end << std::endl;
        std::cout << '\t' << "distance: " << distance << std::endl;
        std::cout << std::endl;
#endif
        result += distance;
    }
    return result;
}

int main(int argc, char *argv[])
{
    std::map<Segment, int, SegmentComparator> distances = define_distances();
#ifdef DEBUG
    std::cout << "[DEBUG] Distances defined." << std::endl;
#endif
#ifdef TEST
    std::string program = "roygbv";
#else
    std::string program = read_program();
#endif
#ifdef DEBUG
    std::cout << "[DEBUG] Program read." << std::endl;
    std::cout << "[DEBUG] " << program << std::endl;
#endif
    program = optimize_program(program);
#ifdef DEBUG
    std::cout << "[DEBUG] Program optimized." << std::endl;
    std::cout << "[DEBUG] " << program << std::endl;
#endif
    unsigned int result = compute_program_distance(program, distances);
    std::cout << "Result: " << result << std::endl;
    return 0;
}