#include <iostream>
#include "archiver.h"
#include "argparser.h"
#include "infocoder.h"

struct Flags {
	char archive_path[kMaxPathLenth - 1] = {};
	bool create_flag = false;
	bool list_flag = false;
	bool extract_flag = false;
	bool append_flag = false;
	bool delete_flag = false;
	bool merge_flag = false;
	char positional_arg[kMaxPathLenth - 1] = {};
	int data_bytes = 4;
	bool is_not_extended = false;
};


void AddFlags(nargparse::ArgumentParser& parser, Flags& flags) {

	nargparse::AddArgument(parser, "-f", "--file", &flags.archive_path,
		 "Archive path", nargparse::kNargsRequired);

	nargparse::AddArgument(parser, "-b", "--data-bytes", &flags.data_bytes,
		"Data bytes", nargparse::kNargsOptional);

	nargparse::AddArgument(parser, &flags.positional_arg, "Files", nargparse::kNargsZeroOrMore);

	nargparse::AddFlag(parser, "-c", "--create", &flags.create_flag, "Create");
	nargparse::AddFlag(parser, "-l", "--list", &flags.list_flag, "List");
	nargparse::AddFlag(parser, "-x", "--extract", &flags.extract_flag, "Extract");
	nargparse::AddFlag(parser, "-a", "--append", &flags.append_flag, "Append");
	nargparse::AddFlag(parser, "-d", "--delete", &flags.delete_flag, "Delete");
	nargparse::AddFlag(parser, "-A", "--concatenate", &flags.merge_flag, "Merge");
	nargparse::AddFlag(parser, "-e", "--not-extended", &flags.is_not_extended, "Extended");
	nargparse::AddHelp(parser);
}


void ProcessArchiving(nargparse::ArgumentParser& parser, Flags& flags,
                    int argc, char* argv[]) {
    
	if (!nargparse::Parse(parser, argc, argv)) {
		std::cerr << "Parse error\n";
	}
	int count_flags = flags.create_flag + flags.list_flag + flags.extract_flag + flags.append_flag + flags.delete_flag + flags.merge_flag;
	if (count_flags == 0 && !parser.help_status) {
		std::cerr << "Command not given"; 
	}
	if (count_flags > 1) {
		std::cerr << "More than one command given";
	}

	Archiver archive;

	if (flags.create_flag) {
		archive.CreateArchive(flags.archive_path, flags.data_bytes, !flags.is_not_extended);
        int count_files = nargparse::GetRepeatedCount(parser, "Files");
        if (count_files == 0) {
            std::cerr << "File not given\n";
        } else {
            const char* file_name = nullptr;
            for (int i = 0; i < count_files; ++i) {
                bool correct = nargparse::GetRepeated(parser, "Files", i, &file_name);
                if (!correct) {
                    std::cerr << "Incorrect file\n";
                    break;
                }
                archive.AddFile(flags.archive_path, file_name);
            }
        }
	}
    if (flags.list_flag) {
        archive.ListFiles(flags.archive_path);
    }
    if (flags.extract_flag) {
        int count_files = nargparse::GetRepeatedCount(parser, "Files");
        if (count_files == 0) {
            archive.ExtractFile(flags.archive_path, "", true);
        } else {
            const char* file_name = nullptr;
            for (int i = 0; i < count_files; ++i) {
                bool correct = nargparse::GetRepeated(parser, "Files", i, &file_name);
                if (!correct) {
                    std::cerr << "Incorrect file\n";
                    break;
                }
                archive.ExtractFile(flags.archive_path, file_name, false);
            }
        }
    }
    if (flags.append_flag) {
        int count_files = nargparse::GetRepeatedCount(parser, "Files");
        if (count_files == 0) {
            std::cerr << "File not given\n";
        } else {
            const char* file_name = nullptr;
            for (int i = 0; i < count_files; ++i) {
                bool correct = nargparse::GetRepeated(parser, "Files", i, &file_name);
                if (!correct) {
                    std::cerr << "Incorrect file\n";
                    break;
                }
                archive.AddFile(flags.archive_path, file_name);
            }
        }
    }
    if (flags.delete_flag) {
        int count_files = nargparse::GetRepeatedCount(parser, "Files");
        if (count_files == 0) {
            std::cerr << "File not given\n";
        } else {
            const char* file_name = nullptr;
            for (int i = 0; i < count_files; ++i) {
                bool correct = nargparse::GetRepeated(parser, "Files", i, &file_name);
                if (!correct) {
                    std::cerr << "Incorrect file\n";
                    break;
                }
                archive.AddFile(flags.archive_path, file_name);
            }
        }
    }
    if (flags.merge_flag) {
        int count_files = nargparse::GetRepeatedCount(parser, "Files");
        if (count_files != 2) {
            std::cerr << "Need 2 archives to merge\n";
        } else {
            const char* archive1 = nullptr;
            const char* archive2 = nullptr;
            bool correct1 = nargparse::GetRepeated(parser, "Files", 0, &archive1);
            bool correct2 = nargparse::GetRepeated(parser, "Files", 1, &archive2);
            if (!correct1 || !correct2) {
                std::cerr << "Incorrect archives\n";
            } else {
                archive.MergeArchives(archive1, archive2, flags.archive_path);
            }
        }
    }
}


int main(int argc, char* argv[]) {
    nargparse::ArgumentParser parser = nargparse::CreateParser("hamarc", kMaxPathLenth - 1);

	Flags flags;

    AddFlags(parser, flags);

    ProcessArchiving(parser, flags, argc, argv);
    nargparse::FreeParser(parser);
	return 0;
}