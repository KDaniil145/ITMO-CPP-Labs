#include "InOutInterface.h"
#include "DataBase.h"
#include "Response.h"
#include <iostream>
#include <string>
#include <vector>
#include <variant>
#include <cctype>


namespace inout_interface {
    namespace details {
        std::string RecursiveFormat(const Response& response, const std::string& prefix, const std::string& spaces) {

            return std::visit(OverloadResponse {
                [&](Nil) { 
                    return prefix + "(nil)" + "\n";
                },

                [&](const Number& number) {
                    return prefix + "(integer) " + std::to_string(number.value) + "\n";
                },

                [&](const SimpleString& string) {
                    return prefix + string.value + "\n";
                },

                [&](const BulkString& string) {
                    return prefix + "\"" + string.value + "\"" + "\n";
                },

                [&](const Error& error) {
                    return prefix + "(error) " + error.message + "\n";
                },

                [&](const Array& array) {
                    std::string res;

                    if (array.values.empty()) {
                        return prefix + "(empty array)\n";
                    }

                    for (size_t i = 0; i < array.values.size(); ++i) {
                        std::string cur_line;

                        cur_line = (i == 0) ? prefix : spaces;
                        cur_line += std::to_string(i + 1) + ") ";

                        std::string updated_spaces(cur_line.length(), ' ');

                        res += RecursiveFormat(array.values[i].response, cur_line, updated_spaces);
                    }

                    return res;
                }

            }, response);
        }
    }

    
    void RunExcecutions(DataBase& data_base) {
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(NULL);

        std::string input_line;
        std::string command_name;
        std::vector<std::string> arguments;
        
        arguments.reserve(16);

        while (std::getline(std::cin, input_line)) {

            ParseInput(input_line, command_name, arguments);

            std::string upper_command = command_name;
            for (char& sym : upper_command) {
                sym = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
            }

            if (upper_command == "EXIT") { 
                break;
            }

            try {
                Response execution_result = data_base.Execute(command_name, arguments);

                if (details::IsError(execution_result)) {
                    std::cerr << FormatResponse(execution_result);
                } else {
                    std::cout << FormatResponse(execution_result);
                }

            } catch (const std::bad_alloc&) {
                std::cerr << FormatResponse(
                    Error{"memory allocation failed"}
                );

            } catch (const std::length_error&) {
                std::cerr << FormatResponse(
                    Error{"container size limit exceeded"}
                );

            } catch (const std::exception& error) {
                std::cerr << FormatResponse(
                    Error{std::string{"internal error: "} + error.what()}
                );
                break;

            } catch (...) {
                std::cerr << FormatResponse(
                    Error{"unknown internal error"}
                );
                break;
            }
        }
    }


    void ParseInput(const std::string& input_line, std::string& out_command, std::vector<std::string>& out_args) {
        out_command.clear();
        out_args.clear();

        bool in_quotes = false;
        bool is_first_argument = true;
        bool has_argument = false;
        
        std::string current_argument;
        current_argument.reserve(64);

        auto save_argument = [&]() {
            if (has_argument) {
                if (is_first_argument) {
                    out_command = current_argument;
                    is_first_argument = false;
                } else {
                    out_args.push_back(current_argument);
                }
                current_argument.clear();
                has_argument = false;
            }
        };

        for (char sym : input_line) {
            if (sym == '"') {
                in_quotes = !in_quotes;
                has_argument = true;
            } 
            else if (sym == ' ' && !in_quotes) {
                save_argument();
            } 
            else {
                current_argument += sym;
                has_argument = true;
            }
        }
        
        save_argument();
    }
}