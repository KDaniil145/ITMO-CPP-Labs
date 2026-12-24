#include <cctype>
#include <cstdio>
#include <cstring>
#include <iostream>

const int kBufferSize = 32;
const int kMaxWordSize = 101; // The maximum word length is 100 +1 for \0
const int kMaxNumberPairs = 1024;

enum ErrorCode {
    kOk,
    kKeyError,
    kArgumenstError,
    kFileError,
    kSyntaxError,
    kNegative
};

void IssueErrorNotification(ErrorCode error) {
    if (error == kKeyError) {
        std::cerr << "The file contains an unavailable key\n";
    } else if (error == kArgumenstError) {
        std::cerr << "Required parameters are missing\n";
    } else if (error == kFileError) {
        std::cerr << "Error when working with files\n";
    } else if (error == kSyntaxError) {
        std::cerr << "Syntax error in the template\n"; 
    } else if (error == kNegative) {
        std::cerr << "Incorrect characters in the file\n";
    }
}


struct Arguments {
    char* template_ptr = nullptr;
    char* data_ptr = nullptr;
    char* output_ptr = nullptr;
};

struct ArgInfo {
    const char* kShortArg;
    const char* kLongArg;
    const int size_long_arg;
    char*& ptr;
};

void IsValidArguments(Arguments args, bool words, ErrorCode& error) {
    if (!(args.template_ptr && args.data_ptr && words)) {
        error = kArgumenstError;
    }
}


void GetArgument(ArgInfo& arg, char* argv[], int& cnt_words, ErrorCode& error, int i) {
    if (i != 1 && strcmp(argv[i - 1], arg.kShortArg) == 0) {
        if (arg.ptr) {
            error = kArgumenstError;
            return;
        }
        arg.ptr = argv[i]; 
        cnt_words += 2;
    } 
    if (strncmp(argv[i], arg.kLongArg, arg.size_long_arg) == 0) {
        if (arg.ptr) {
            error = kArgumenstError;
            return;
        }
        char* ind_path = strchr(argv[i], '=') + 1;
        arg.ptr = ind_path;
        cnt_words += 1;
    } 
}

void PerformArgumentsParsing(Arguments& argums_ptr, int argc, char* argv[], ErrorCode& error, int& cnt_words) {
    ++cnt_words;
    
    ArgInfo templ = {"-t", "--template=", sizeof("--template=") - 1, argums_ptr.template_ptr};
    ArgInfo data =  {"-d", "--data=", sizeof("--data=") - 1, argums_ptr.data_ptr};
    ArgInfo outp =  {"-o", "--output=", sizeof("--output=") - 1, argums_ptr.output_ptr};

    for (int i = 1; i < argc; ++i) {
        GetArgument(templ, argv, cnt_words, error, i); 
        GetArgument(data,  argv, cnt_words, error, i);
        GetArgument(outp,  argv, cnt_words, error, i);
        if (error) {
            return;
        }
    }
    bool match_words = (argc == cnt_words);
    IsValidArguments(argums_ptr, match_words, error);
}


std::size_t GetBufferLenth(char* word) {
    std::size_t len = 0;
    while (*(word + len) != '\0') { ++len; }
    return len;
}

bool IsEndStrign(char buffer[]) {
	return ((buffer[kBufferSize - 2] == '\n') || (GetBufferLenth(buffer) != kBufferSize - 1));
}

void DoSkipLine(char* buffer, std::FILE* file) {
    if (IsEndStrign(buffer)) {
        return;
    }
    while ((std::fgets(buffer, kBufferSize, file)) != NULL) {
        if (IsEndStrign(buffer)) {
            return;
        }
    }
}

bool CheckCommment(char* buffer) {
	if (buffer[0] == '#' || (buffer[0] == '/' && buffer[1] == '/')) {
		return true;
	}
	return false;
}

bool IsNameSymbol(char symbol) {
    if (('a' <= symbol && symbol <= 'z') || ('A' <= symbol && symbol <= 'Z') ||
        ('0' <= symbol && symbol <= '9') || (symbol == '_')) {
        return true;
    }
    return false;
}


struct DataArguments {
    char key[kMaxWordSize] {};
    char value[kMaxWordSize] {};
};

struct DataBuffer {
    char buffer[kBufferSize];
    std::size_t buffer_index = 0;
    char* ptr;
    char sym;
};

struct ParsePosition {
    bool was_equal = false;
    char current_key[kMaxWordSize];
    char current_value[kMaxWordSize];
    int current_key_index = 0;
    int current_value_index = 0;
};

void MakingWord(ParsePosition& pos, char sym) {
    if (!pos.was_equal) {
        pos.current_key[pos.current_key_index] = sym;
        ++pos.current_key_index;
    } else {
        pos.current_value[pos.current_value_index] = sym;
        ++pos.current_value_index;
    }
}

void EndLineProcessing(ParsePosition& pos, int& count_pairs) {
    pos.was_equal = false;
    pos.current_key[pos.current_key_index] = '\0';
    pos.current_value[pos.current_value_index] = '\0';
    pos.current_key_index = 0;
    pos.current_value_index = 0;
    ++count_pairs;
}

void AddNewValue(ParsePosition pos, DataArguments* keys_values) {
    int i = 0;
    while ((strcmp(pos.current_key, keys_values[i].key) != 0) && 
           (strcmp(keys_values[i].key, "\0") != 0)) {
        ++i;
    }
    strcpy(keys_values[i].key, pos.current_key);
    strcpy(keys_values[i].value, pos.current_value);
}

void PerformDataParsing(Arguments& path, DataArguments* keys_values, ErrorCode& error, int& count_pairs) {
    std::FILE* data_file = std::fopen(path.data_ptr, "r");
    
    if (!data_file) {
        error = kFileError;
        return;
    }

    DataBuffer data_buff;
    ParsePosition pos;
    bool is_comment = false;

	while ((std::fgets(data_buff.buffer, kBufferSize, data_file)) != NULL) {
        
		if (data_buff.buffer_index == 0) {
            is_comment = CheckCommment(data_buff.buffer);
            if (is_comment) {
                DoSkipLine(data_buff.buffer, data_file);
                continue;
            }
        }
        
        data_buff.ptr = data_buff.buffer;
        while ((data_buff.sym = *data_buff.ptr) != '\0') {
            if (data_buff.sym == ' ') { 
            } else if (IsNameSymbol(data_buff.sym)) {
                MakingWord(pos, data_buff.sym);
            } else if (data_buff.sym == '=' && !pos.was_equal) { 
                pos.was_equal = true;
            } else if (data_buff.sym == '\n') { 
                EndLineProcessing(pos, count_pairs);
                AddNewValue(pos, keys_values);
            } else {
                error = kNegative;
                return;
            }
            ++data_buff.ptr;
        }
        ++data_buff.buffer_index;
        if (IsEndStrign(data_buff.buffer)) {
            data_buff.buffer_index = 0;
        }
	}
    if (!is_comment) {
        EndLineProcessing(pos, count_pairs);
        AddNewValue(pos, keys_values);
    }
    std::fclose(data_file);
}


struct Braces {
    bool was_open_brace = false;
    bool was_close_brace = false;
    bool finding_key_mode = false;
};

struct Buffers {
    char buffer[kBufferSize] {};
    std::size_t buffer_lenth;
    char previous_buffer[kBufferSize] {};
    std::size_t previous_lenth = kBufferSize;
    char out_buffer[kBufferSize];
};

struct CursorState {
    char sym;
    char* ptr;
    std::size_t ind;
    std::size_t out_ind;
};

struct WordBuffer {
    char key[kMaxWordSize] = {};
    int letter_index = 0;
};

char* GetValue(DataArguments* key_value, char* necessary) {
    char* value = nullptr;
    int i = 0;
    for (int i = 0; i < kMaxNumberPairs; ++i) {
        if (strcmp(key_value[i].key, necessary) == 0) {
            value = key_value[i].value;
            break;
        }
    }
    return value;
}


void ChangeBracesFlags(Braces& braces_flags, char sym) {
    if (sym == '{') {
        braces_flags.was_open_brace = true;
        braces_flags.was_close_brace = false;
    } else if (sym == '}') {
        braces_flags.was_close_brace = true;
        braces_flags.was_open_brace = false;
    } else {
        braces_flags.was_open_brace = false;
        braces_flags.was_close_brace = false;
    }
}

void ReintEndMark(
    Braces& braces_flags, CursorState& cursor, WordBuffer& word) {

    braces_flags.finding_key_mode = false;
    word.key[word.letter_index] = '\0';
    word.letter_index = 0;
    cursor.out_ind = cursor.ind + 1;
}

void OpenFiles(std::FILE*& template_file, std::FILE*& output_file, 
               Arguments& path, ErrorCode& error) {
    
    template_file = std::fopen(path.template_ptr, "r");
    output_file = stdout;
    if (path.output_ptr != nullptr) {
        output_file = std::fopen(path.output_ptr, "w");
    }
    if (!template_file || !output_file) {
        error = kFileError;
    }
}

void EndLineCase(Braces& braces_flags, Buffers& buff,
                 CursorState& cursor, std::FILE* output_file) {
    if (buff.buffer[buff.buffer_lenth - 1] != '{') {
        fputs(buff.out_buffer + cursor.out_ind, output_file);
    } else {
        strcpy(buff.previous_buffer, buff.out_buffer + cursor.out_ind);
        buff.previous_lenth = cursor.ind - cursor.out_ind + 1;
    }
}

void CompilingWord(CursorState& cursor, WordBuffer& word, ErrorCode& error) {
    if (cursor.sym == ' ') {
    } else if (IsNameSymbol(cursor.sym)) {
        word.key[word.letter_index] = cursor.sym;
        ++word.letter_index;
        if (word.letter_index > kMaxWordSize - 1) {
            error = kSyntaxError;
            return;
        }
    } else if (cursor.sym == '\n') {
        error = kSyntaxError;
        return;
    } else {
        error = kNegative;
        return;
    }
}

void StartingPositionCase(Braces& braces_flags, Buffers& buff,
                          CursorState& cursor, std::FILE* output_file) {
    if (cursor.sym == '{') {
        braces_flags.finding_key_mode = true;
        buff.previous_buffer[buff.previous_lenth - 1] = '\0';
        fputs(buff.previous_buffer, output_file);
    } else {
        fputs(buff.previous_buffer, output_file);
    }
}

void TryOutputValue(Braces& braces_flags, WordBuffer& word,
                    CursorState& cursor, DataArguments* arr,
                    std::FILE* output_file, ErrorCode& error) {

    if (braces_flags.was_close_brace) {
        ReintEndMark(braces_flags, cursor, word);
        char* value = GetValue(arr, word.key);
        if (value) {
            fputs(value, output_file);
        } else {
            error = kKeyError;
            return;
        }
    }
}

void TryOutputBeforeLabel(Braces& braces_flags, Buffers& buff,
                          CursorState& cursor, std::FILE* output_file) {
    if (braces_flags.was_open_brace) {
        buff.out_buffer[cursor.ind - 1] = '\0';
        fputs(buff.out_buffer + cursor.out_ind, output_file);
        braces_flags.finding_key_mode = true;
    }
}

void PerformTemplateParsing(
    Arguments path, 
    DataArguments *arr,
    ErrorCode& error) {
    
    std::FILE* template_file;
    std::FILE* output_file;
    OpenFiles(template_file, output_file, path, error);

    if (error) {
        return;
    }

    Braces braces_flags;
    Buffers buff; 
    WordBuffer word;

    while ((std::fgets(buff.buffer, kBufferSize, template_file)) != NULL) {
        buff.buffer_lenth = GetBufferLenth(buff.buffer);
        strcpy(buff.out_buffer, buff.buffer);

        CursorState cursor = {.ptr = buff.buffer, .ind = 0, .out_ind = 0};

        while ((cursor.sym = *(cursor.ptr + cursor.ind)) != '\0') {
            if (braces_flags.finding_key_mode) {
                if (cursor.sym == '}') {
                    TryOutputValue(braces_flags, word, cursor, arr, output_file, error);
                } else {
                    CompilingWord(cursor, word, error);
                }
            } else if (cursor.ind == 0 && braces_flags.was_open_brace) {
                StartingPositionCase(braces_flags, buff, cursor, output_file);
            } else if (cursor.sym == '{') {
                TryOutputBeforeLabel(braces_flags, buff, cursor, output_file);
            }

            if (*(cursor.ptr + cursor.ind + 1) == '\0' && !braces_flags.finding_key_mode) {
                EndLineCase(braces_flags, buff, cursor, output_file);
            }

            if (braces_flags.was_close_brace && braces_flags.finding_key_mode && cursor.sym != '}' ) {
                error = kSyntaxError;
                return;
            }
            
            ChangeBracesFlags(braces_flags, cursor.sym);
            ++cursor.ind;

            if (error) {
                return;
            }
        }
    }
    
    if (braces_flags.finding_key_mode) {
        error = kSyntaxError;
        return;
    }
    if (braces_flags.was_open_brace) {
        fputs(buff.previous_buffer, output_file);
    }
}


int main(int argc, char* argv[]) {
    ErrorCode error = kOk;
    Arguments path;
    int count_args = 0;
    PerformArgumentsParsing(path, argc, argv, error, count_args);

    IssueErrorNotification(error);
    if (error) {
        return error;
    }

    DataArguments keys_values[kMaxNumberPairs];
    int count_pairs = 0;
    PerformDataParsing(path, keys_values, error, count_pairs);

    PerformTemplateParsing(path, keys_values, error);

    IssueErrorNotification(error);
    return error;
}