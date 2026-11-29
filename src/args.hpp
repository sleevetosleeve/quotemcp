#include <string>
#include <tuple>
#include <list>

class Args {
public:
    static std::string session_ids_file;
    static bool show_usage;
    static std::string usage;

    static std::tuple<int, std::list<std::string>> parse(int argc, char* argv[]);
    
};
