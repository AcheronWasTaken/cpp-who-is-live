#include <iostream>
#include <argparse.hpp>
#include <json.hpp>
#include <filesystem>
#include "cmd.h"
#include "bin.h"

using acheron::bin;
namespace fs = std::filesystem;

bool initialize_data(const std::string& data_folder) {
	return fs::create_directories(bin + data_folder);
}

int parse(argparse::ArgumentParser& parser) {
	try {
		program.parse_args(argc, argv)
	} catch (const std::exception& err) {
		std::cerr << err.what() << std::endl;
		std::cerr << program;
		return 1;
	}
}

void prepare(argparse::ArgumentParser& parser) {
	parser.add_description("A small CLI tool to check your oshi's streaming status!")

	parser.add_argument("--api-key")
		.help("optionally supply a manual api key")
		.default_value("");
}

void run(argparse::ArgumentParser& program, const std::string& data_folder) {
	acheron::cmd::holowil(
		bin + data_folder,
		program.get<std::string>("--api-key")
	);
}

int main(int agrc, char* argv[]) {
	argparse::ArgumentParser program("holowil");

	std::string data_folder = "/data/holowil"

	initialize_data(data_folder);
	prepare(program);
	
	if (parse(program) != 0) {
		return 1;
	}

	//run(program);
}
