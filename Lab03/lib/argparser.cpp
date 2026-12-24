#include "argparser.h"
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include <cctype>

namespace nargparse {
    char* SaveStringInHeap(const char* str) {
        if (!str) {
            return nullptr;
        }

        size_t len = strlen(str);
        char* str_in_heap = static_cast<char*>(malloc(len + 1)); 

        if (str_in_heap) {
            strcpy(str_in_heap, str);
        }
        return str_in_heap;
    }
    
    void MakeArgumentsExplain(ArgumentParser& parser) {
        size_t min_capacity_need = parser.args_count + 1;

        if (parser.args_capacity < min_capacity_need) {
            size_t new_size = min_capacity_need * 2 + 8;

            if (new_size < min_capacity_need) {
                new_size = min_capacity_need;
            }

            Argument* new_args = static_cast<Argument*>(realloc(parser.arguments, new_size * sizeof(Argument)));
            
            if (!new_args) {
                return ;
            }   
            
            parser.arguments = new_args;
            parser.args_capacity = new_size;
        }
    }


    ArgumentParser CreateParser(const char* program_name, const size_t arg_lenth) {
        ArgumentParser parser;
        parser.program = program_name;
        parser.max_arg_lenth = arg_lenth;
        return parser;
    }


    void FreeParser(ArgumentParser& parser) {
        for (size_t i = 0; i < parser.args_count; ++i) {
            Argument& arg = parser.arguments[i];
            
            free(arg.short_argument);
            free(arg.long_argument);
            free(arg.comment);
            free(arg.name);
            
            switch (arg.value_type) {
                case kIntType:
                    free(arg.repeated_storage.int_values);
                    arg.repeated_storage.int_values = nullptr;
                    break;
                    
                case kFloatType:
                    free(arg.repeated_storage.float_values);
                    arg.repeated_storage.float_values = nullptr;
                    break;
                    
                case kCharType:
                    for (size_t j = 0; j < arg.repeated_count; ++j) {
                        free((void*)arg.repeated_storage.char_values[j]);
                    }
                    free(arg.repeated_storage.char_values);
                    arg.repeated_storage.char_values = nullptr;
                    break;
            }
            
            arg.repeated_count = 0;
            arg.repeated_capacity = 0;
        }
        
        free(parser.arguments);
        parser.arguments = nullptr;
        parser.args_count = 0;
        parser.args_capacity = 0;
    }


    void AddFlag(ArgumentParser& parser, 
            const char* short_arg,
            const char* long_arg, 
            bool* value, 
            const char* name, 
            const bool flag) {
         
        MakeArgumentsExplain(parser);
        Argument& arg = parser.arguments[parser.args_count];
        arg = Argument();
        ++parser.args_count;

        arg.short_argument = SaveStringInHeap(short_arg);
        arg.long_argument = SaveStringInHeap(long_arg);
        arg.name = SaveStringInHeap(name);
        arg.storage.bool_ptr = value;
        arg.is_named_argument = true;
        arg.is_flag = true;
        *value = flag;
    }


    void AddArgument(ArgumentParser& parser, 
                    int* value, 
                    const char* name_argument,
                    const CountArgs nargs_type,
                    bool (*const func)(const int&),
                    const char* comment
                    ) {
    
        MakeArgumentsExplain(parser);
        Argument& arg = parser.arguments[parser.args_count];
        memset(&arg, 0, sizeof(Argument));
        ++parser.args_count;
        
        arg.value_type = kIntType;
        arg.storage.int_ptr = value;
        arg.name = SaveStringInHeap(name_argument);
        arg.nargs_type = nargs_type;
        arg.validator.int_validator = func;
        arg.comment = SaveStringInHeap(comment);
    }

    void AddArgument(ArgumentParser& parser, 
                     float* value, 
                     const char* name_argument,
                     const CountArgs nargs_type,
                     bool (*const func)(const float&),
                     const char* comment
                    ) {
        MakeArgumentsExplain(parser);
        Argument& arg = parser.arguments[parser.args_count];
        memset(&arg, 0, sizeof(Argument));
        ++parser.args_count;
        
        arg.value_type = kFloatType;
        arg.storage.float_ptr = value;
        arg.name = SaveStringInHeap(name_argument);
        arg.nargs_type = nargs_type;
        arg.validator.float_validator = func;
        arg.comment = SaveStringInHeap(comment);
    }
                    
    void AddArgument(ArgumentParser& parser,
                        char (*const value)[], 
                        const char* name_argument,
                        const CountArgs nargs_type,
                        bool (*const func)(const char *const &),
                        const char* comment
                    ) {
        MakeArgumentsExplain(parser);
        Argument& arg = parser.arguments[parser.args_count];
        memset(&arg, 0, sizeof(Argument));
        ++parser.args_count;
        
        arg.value_type = kCharType;
        arg.storage.char_ptr = *value; 
        arg.name = SaveStringInHeap(name_argument);
        arg.nargs_type = nargs_type;
        arg.validator.char_validator = func;
        arg.comment = SaveStringInHeap(comment);
    }


    void AddArgument(ArgumentParser& parser,
                     const char* short_arg,
                     const char* long_arg,
                     int* value,
                     const char* name,
                     const CountArgs nargs_type, 
                     bool (*const func)(const int&),
                     const char* comment
                     ) {

        MakeArgumentsExplain(parser);
        Argument& arg = parser.arguments[parser.args_count];
        memset(&arg, 0, sizeof(Argument));
        ++parser.args_count;

        arg.value_type = kIntType;
        arg.short_argument = SaveStringInHeap(short_arg);
        arg.long_argument = SaveStringInHeap(long_arg);
        arg.storage.int_ptr = value;
        arg.name = SaveStringInHeap(name);
        arg.nargs_type = nargs_type;
        arg.validator.int_validator = func;
        arg.comment = SaveStringInHeap(comment);
        arg.is_named_argument = true;
    }

    void AddArgument(ArgumentParser& parser,
                     const char* short_arg,
                     const char* long_arg,
                     float* value,
                     const char* name,
                     const CountArgs nargs_type, 
                     bool (*const func)(const float&),
                     const char* comment
                     ) {

        MakeArgumentsExplain(parser);
        Argument& arg = parser.arguments[parser.args_count];
        memset(&arg, 0, sizeof(Argument));
        ++parser.args_count;

        arg.value_type = kFloatType;
        arg.short_argument = SaveStringInHeap(short_arg);
        arg.long_argument = SaveStringInHeap(long_arg);
        arg.name = SaveStringInHeap(name);
        arg.storage.float_ptr = value;
        arg.nargs_type = nargs_type;
        arg.validator.float_validator = func;
        arg.comment = SaveStringInHeap(comment);
        arg.is_named_argument = true;
    }

    void AddArgument(ArgumentParser& parser,
                     const char* short_arg,
                     const char* long_arg,
                     char (*const value)[],
                     const char* name,
                     const CountArgs nargs_type, 
                     bool (*const func)(const char* const&),
                     const char* comment
                     ) {
        MakeArgumentsExplain(parser);
        Argument& arg = parser.arguments[parser.args_count];
        memset(&arg, 0, sizeof(Argument));
        ++parser.args_count;

        arg.value_type = kCharType;
        arg.short_argument = SaveStringInHeap(short_arg);
        arg.long_argument = SaveStringInHeap(long_arg);
        arg.name = SaveStringInHeap(name);
        arg.storage.char_ptr = *value;
        arg.nargs_type = nargs_type;
        arg.validator.char_validator = func;
        arg.comment = SaveStringInHeap(comment);
        arg.is_named_argument = true;
    }


    size_t GetRepeatedCount(ArgumentParser& parser, const char* argument_name) { 
        for (size_t i = 0; i < parser.args_count; ++i) {
            if (parser.arguments[i].name && strcmp(parser.arguments[i].name, argument_name) == 0) {
                return parser.arguments[i].repeated_count;
            }
        }
        return 0;
    }

    bool GetRepeated(ArgumentParser& parser, const char* argument_name, 
                     int index, int* value) { 
        for (size_t i = 0; i < parser.args_count; ++i) {
            Argument& arg = parser.arguments[i];
            if (arg.name && strcmp(arg.name, argument_name) == 0) {
                if (index < arg.repeated_count) {
                    *value = arg.repeated_storage.int_values[index];
                    return true;
                }
                break;
            }
        }
        
        return false;
    }
    
    bool GetRepeated(ArgumentParser& parser, const char* argument_name,
                     int index, float* value) {
        for (size_t i = 0; i < parser.args_count; ++i) {
            Argument& arg = parser.arguments[i];
            if (arg.name && strcmp(arg.name, argument_name) == 0) {
                if (index < arg.repeated_count) {
                    *value = arg.repeated_storage.float_values[index];
                    return true;
                }
                break;
            }
        }
        return false;
    }

    bool GetRepeated(ArgumentParser& parser, const char* argument_name,
                     int index, const char** value) {
        for (size_t i = 0; i < parser.args_count; ++i) {
            Argument& arg = parser.arguments[i];
            if (arg.name && strcmp(arg.name, argument_name) == 0) {
                if (index < arg.repeated_count) {
                    *value = arg.repeated_storage.char_values[index];
                    return true;
                }
                break;
            }
        }
        return false;
    }


    bool ProcessPositionalArgument(ArgumentParser& parser, const char* value_str, size_t& current_pos_index) {
        for (size_t& j = current_pos_index; j < parser.args_count; j++) {
            Argument& arg = parser.arguments[j];
            
            if (!arg.is_named_argument && !arg.is_flag) {
                if (CanIncreaseCount(arg)) {
                    if (ParseAndSaveInHeapValue(parser, arg, value_str)) {
                        return true;
                    } else {
                        return false;
                    }
                }
            }
        }
        
        return false;
    }


    bool CanIncreaseCount(const Argument& arg) {
        switch (arg.nargs_type) {
            case kNargsOptional:
            case kNargsRequired:
                return arg.repeated_count == 0;
                
            case kNargsZeroOrMore:
            case kNargsOneOrMore:
                return true;
        }
        return false;
    }

    
    void EnsureRepeatedCapacity(Argument& arg, size_t min_capacity) {
        if (arg.repeated_capacity >= min_capacity || arg.is_flag) {
            return;
        }

        size_t new_capacity = arg.repeated_capacity * 2 + 8;
        if (new_capacity < min_capacity) {
            new_capacity = min_capacity;
        }
        
        switch (arg.value_type) {
            case kIntType: {
                int* new_data = static_cast<int*>(realloc(arg.repeated_storage.int_values, new_capacity * sizeof(int)));
                if (new_data) {
                    arg.repeated_storage.int_values = new_data;
                    arg.repeated_capacity = new_capacity;
                }
                break;
            }
            case kFloatType: {
                float* new_data = static_cast<float*>(realloc(arg.repeated_storage.float_values, new_capacity * sizeof(float)));
                if (new_data) {
                    arg.repeated_storage.float_values = new_data;
                    arg.repeated_capacity = new_capacity;
                }
                break;
            }
            case kCharType: {
                const char** new_data = static_cast<const char**>(realloc(arg.repeated_storage.char_values, new_capacity * sizeof(const char*)));
                if (new_data) {
                    arg.repeated_storage.char_values = new_data;
                    arg.repeated_capacity = new_capacity;
                }
                break;
            }
        }
    }


    void SaveInHeapValue(Argument& arg, int value) {
        EnsureRepeatedCapacity(arg, arg.repeated_count + 1);
        
        arg.repeated_storage.int_values[arg.repeated_count] = value;
        arg.repeated_count++;
        
        if (arg.repeated_count == 1) {
            *arg.storage.int_ptr = value;
        }
    }

    void SaveInHeapValue(Argument& arg, float value) {
        EnsureRepeatedCapacity(arg, arg.repeated_count + 1);
        
        arg.repeated_storage.float_values[arg.repeated_count] = value;
        arg.repeated_count++;
        
        if (arg.repeated_count == 1) {
            *arg.storage.float_ptr = value;
        }
    }

    void SaveInHeapValue(ArgumentParser& parser, Argument& arg, const char* value) {
        EnsureRepeatedCapacity(arg, arg.repeated_count + 1);
        
        arg.repeated_storage.char_values[arg.repeated_count] = SaveStringInHeap(value);
        arg.repeated_count++;
        
        if (arg.repeated_count == 1) {
            strcpy(arg.storage.char_ptr, value);
    }
    }

    bool ParseAndSaveInHeapValue(ArgumentParser& parser, Argument& arg, const char* value_str) {
        if (arg.is_flag) {
            return false;
        }

        switch (arg.value_type) {
            case kIntType: {
                int value;
                if (!ParseInt(value_str, &value)) return false;
                if (arg.validator.int_validator && !arg.validator.int_validator(value)) return false;
                SaveInHeapValue(arg, value);
                return true;
            }
            case kFloatType: {
                float value;
                if (!ParseFloat(value_str, &value)) return false;
                if (arg.validator.float_validator && !arg.validator.float_validator(value)) return false;
                SaveInHeapValue(arg, value);
                return true;
            }
            case kCharType: {
                if (strlen(value_str) >= parser.max_arg_lenth) return false;
                if (arg.validator.char_validator && !arg.validator.char_validator(value_str)) return false;
                SaveInHeapValue(parser, arg, value_str);
                return true;
            }
        }
    }

    bool ParseInt(const char* str, int* result) {
        char* endptr;
        *result = strtol(str, &endptr, 10);
        return *endptr == '\0';
    }

    bool ParseFloat(const char* str, float* result) {
        char* endptr;
        *result = strtof(str, &endptr);
        return *endptr == '\0';
    }

    bool IsEqualArgument(Argument& arg, size_t arg_lenth, const char* arg_str) {
        bool cmp_len = strlen(arg.long_argument) == arg_lenth;
        bool cmp_str = strncmp(arg.long_argument, arg_str, arg_lenth) == 0;
        if (arg.long_argument && cmp_len && cmp_str) {
            return true;
        }

        cmp_len = strlen(arg.short_argument) == arg_lenth;
        cmp_str = strncmp(arg.short_argument, arg_str, arg_lenth) == 0;
        return (arg.short_argument && cmp_len && cmp_str);
    }

    bool ParseNamedArgument(ArgumentParser& parser, const char* arg_str, size_t& i, 
                            size_t argc, const char* argv[]) {
        for (size_t j = 0; j < parser.args_count; j++) {
            Argument& arg = parser.arguments[j];
            
            if (!arg.is_named_argument) continue;

            if (arg.is_flag) {
                bool is_short_corect = arg.short_argument && strcmp(arg.short_argument, arg_str) == 0;
                bool is_long_correct = arg.long_argument && strcmp(arg.long_argument, arg_str) == 0;

                if (is_short_corect || is_long_correct) {
                    *arg.storage.bool_ptr = true;
                    return true;
                }
                continue;
            }

            const char* equal_sign = strchr(arg_str, '=');
            if (equal_sign) {
                size_t arg_lenth = equal_sign - arg_str;
                if (IsEqualArgument(arg, arg_lenth, arg_str)) {
                    if (!CanIncreaseCount(arg)) {
                        return false;
                    }

                    const char* value = equal_sign + 1;
                    return ParseAndSaveInHeapValue(parser, arg, value);
                }
            } else {
                bool is_short_corect = arg.short_argument && strcmp(arg.short_argument, arg_str) == 0;
                bool is_long_correct = arg.long_argument && strcmp(arg.long_argument, arg_str) == 0;

                if (is_short_corect || is_long_correct) {
                    if (i + 1 >= argc || !CanIncreaseCount(arg)) { 
                        return false; 
                    }
                    const char* value = argv[++i];
                    return ParseAndSaveInHeapValue(parser, arg, value);
                }
            }
        }
        return false;
    }

    bool ValidateNargCounting(ArgumentParser& parser) {
        for (size_t i = 0; i < parser.args_count; i++) {
            Argument& arg = parser.arguments[i];
            if (arg.is_flag) continue;
            if (arg.nargs_type == kNargsRequired && arg.repeated_count == 0) return false;
            if (arg.nargs_type == kNargsOneOrMore && arg.repeated_count == 0) return false;
        }
        return true;
    }

    bool Parse(ArgumentParser parser, const size_t argc, const char* argv[]) {

        for (size_t i = 1; i < argc; i++) {
            if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
                PrintHelp(parser);
                return true;
            }
        }

        size_t current_pos_index = 0;
        for (size_t i = 1; i < argc; i++) {
            if (argv[i][0] == '-' && argv[i][1] != '\0') {
                if (!ParseNamedArgument(parser, argv[i], i, argc, argv)) {
                    return false;
                }
            } else {
                if (!ProcessPositionalArgument(parser, argv[i], current_pos_index)) {
                    return false;
                }
            }
        }
        return ValidateNargCounting(parser);
    }
    
    void AddHelp(ArgumentParser& parser) {
        AddFlag(parser, "-h", "--help", &parser.help_status, "Show this help message");
    }

    void PrintHelp(ArgumentParser& parser) {
        std::cout << "Usage: ";

        if (parser.program) {
            std::cout << parser.program;
        } else {
            std::cout << "program";
        }
        
        for (size_t i = 0; i < parser.args_count; ++i) {
            Argument& arg = parser.arguments[i];
            if (!arg.is_named_argument && !arg.is_flag && arg.name) {
                std::cout << " [" << arg.name << "]";
            }
        }
        std::cout << '\n' << '\n';
        
        std::cout << "Named arguments:" << '\n';
        for (size_t i = 0; i < parser.args_count; ++i) {
            Argument& arg = parser.arguments[i];
            if (arg.is_named_argument) {
                if (arg.short_argument && arg.long_argument) { 
                    std::cout << arg.short_argument << ", " << arg.long_argument; 
                } else if (arg.short_argument) {
                    std::cout << arg.short_argument;
                } else if (arg.long_argument) {
                    std::cout << arg.long_argument;
                }

                if (arg.comment) {
                    std::cout << " - " << arg.comment;
                }
                std::cout << std::endl;
            }
        }
    }
} // namespace nargparse