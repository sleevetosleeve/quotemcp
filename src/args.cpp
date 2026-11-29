#include "args.hpp"
#include <iostream>
#include <tuple>

std::string Args::session_ids_file("");
bool Args::show_usage = false;
std::string Args::usage("quote_mcp [--help] [--session-ids-file /path/to/session-ids-file]");

std::tuple<int, std::list<std::string>> Args::parse(int argc, char* argv[]) {
    int status = 0;
    std::list<std::string> errors;

    session_ids_file = "session_ids";

    for (int i = 1; i < argc; i++) {
        std::string arg(argv[i]);
        if (arg == "--help") {
            show_usage = true;
        } else if (arg == "--session-ids-file") {
            if (argc <= i + 1) {
                errors.push_back("Error: Missing session ids file path argument");
                if (status == 0) {
                    status = -1;
                }
            } else {
                session_ids_file = argv[++i];
            }
        } else if (arg.find("--session-ids-file=") == 0) {
            session_ids_file = arg.substr(19);
        } else {
            errors.push_back("Error: Unknown option \"" + arg + "\"");
            if (status == 0) {
                status = -2;
            }
        }
    }

    return std::make_tuple(status, errors);
}
