#pragma once
#include <cstddef>
#include <iostream>

namespace nargparse {

    enum CountArgs {
        kNargsRequired,
        kNargsOptional,
        kNargsZeroOrMore,
        kNargsOneOrMore
    };

    enum ValueType {
        kIntType,
        kFloatType,
        kCharType
    };


    struct Argument {
        char* name = nullptr;
        char* comment = nullptr;
        char* short_argument = nullptr;
        char* long_argument = nullptr;
        bool is_named_argument = false;
        bool is_flag = false;

        union Pointer{
            int* int_ptr;
            float* float_ptr;
            bool* bool_ptr;
            char* char_ptr;
        } storage;
        
        union Values{
            int* int_values;
            float* float_values;
            const char** char_values;
        } repeated_storage;
        size_t repeated_count = 0;
        size_t repeated_capacity = 0;
        
        union Validator {
            bool (*int_validator)(const int&);
            bool (*float_validator)(const float&);
            bool (*char_validator)(const char *const &);
        } validator;
        
        ValueType value_type;
        CountArgs nargs_type = kNargsRequired;
    };


    struct ArgumentParser {
        const char* program = nullptr;
        Argument* arguments = nullptr;
        size_t args_count = 0;
        size_t args_capacity = 0;
        size_t max_arg_lenth = 0;
        bool help_status = false;
    };

    char* SaveStringInHeap(const char* str);

    ArgumentParser CreateParser(const char* string, const size_t arg_lenth);
    void FreeParser(ArgumentParser& parser);
    bool Parse(ArgumentParser parser, const size_t argc, const char* argv[] );

    void AddHelp(ArgumentParser& parser);
    void PrintHelp(ArgumentParser& parser);

    void AddFlag(ArgumentParser& parser, 
                 const char* short_arg,
                 const char* long_arg, 
                 bool* value, 
                 const char* comment, 
                 const bool flag = false);
    
    void AddArgument(ArgumentParser& parser, 
                     int* value, 
                     const char* name_argument,
                     const CountArgs nargs_type = kNargsRequired,
                     bool (*const func)(const int&) = nullptr,
                     const char* comment = nullptr);
    void AddArgument(ArgumentParser& parser, 
                     float* value, 
                     const char* name_argument,
                     const CountArgs nargs_type = kNargsRequired,
                     bool (*const func)(const float&) = nullptr,
                     const char* comment = nullptr);
    void AddArgument(ArgumentParser& parser,
                        char (*const value)[], 
                        const char* name_argument,
                        const CountArgs nargs_type = kNargsRequired,
                        bool (*const func)(const char *const &) = nullptr,
                        const char* comment = nullptr);

    void AddArgument(ArgumentParser& parser,
                     const char* short_arg,
                     const char* long_arg,
                     int* value,
                     const char* comment,
                     const CountArgs nargs_type = kNargsRequired, 
                     bool (*const func)(const int&) = nullptr,
                     const char* error = nullptr);
    void AddArgument(ArgumentParser& parser,
                     const char* short_arg,
                     const char* long_arg,
                     float* value,
                     const char* comment,
                     const CountArgs nargs_type = kNargsRequired, 
                     bool (*const func)(const float&) = nullptr,
                     const char* error = nullptr);
    void AddArgument(ArgumentParser& parser,
                     const char* short_arg,
                     const char* long_arg,
                     char (*const value)[],
                     const char* comment,
                     const CountArgs nargs_type = kNargsRequired, 
                     bool (*const func)(const char* const&) = nullptr,
                     const char* error = nullptr);


    size_t GetRepeatedCount(ArgumentParser& parser, const char* string);

    bool GetRepeated(ArgumentParser& parser, const char* string, 
                     int index, int* value);
    bool GetRepeated(ArgumentParser& parser, const char* string,
                     int index, float* value);
    bool GetRepeated(ArgumentParser& parser, const char* string,
                     int index, const char** value);


    bool ParseNamedArgument(ArgumentParser& parser, const char* arg_str, size_t& i, 
                            size_t argc, const char* argv[]);
    bool ProcessPositionalArgument(ArgumentParser& parser, 
                                   const char* value_str, size_t& current_pos_index);
    bool ValidateNargCounting(ArgumentParser& parser);
    
    bool ParseAndSaveInHeapValue(ArgumentParser& parser, Argument& arg, const char* value_str);
    bool CanIncreaseCount(const Argument& arg);
    void EnsureRepeatedCapacity(Argument& arg, size_t min_capacity);
    bool IsEqualArgument(Argument& arg, size_t arg_lenth, const char* string);
    
    bool ParseInt(const char* str, int* result);
    bool ParseFloat(const char* str, float* result);
    
    void SaveInHeapValue(Argument& arg, int value);
    void SaveInHeapValue(Argument& arg, float value);
    void SaveInHeapValue(ArgumentParser& parser, Argument& arg, const char* value);
} // namespace nargparse