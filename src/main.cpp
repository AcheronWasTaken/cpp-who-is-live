#include <iostream>
#include <argparse.hpp>
#include <json.hpp>
#include <filesystem>
#include <string>
#include "cmd.h"
#include "bin.h"
#include "exceptions.hpp"

using acheron::bin;
namespace fs = std::filesystem;
using namespace acheron::exceptions;

void initialize_data(const std::string& data_folder) {
	fs::create_directories(bin + data_folder);
}

int parse(argparse::ArgumentParser& parser, int argc, char* argv[]) {
	try {
		parser.parse_args(argc, argv);
		return 0;
	} catch (const std::exception& err) {
		std::cerr << err.what() << std::endl;
		std::cerr << parser;
		return 1;
	}
}

void prepare(argparse::ArgumentParser& parser) {
	parser.add_description("A small CLI tool to check your oshi's streaming status!");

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

int main(int argc, char* argv[]) {
	argparse::ArgumentParser program("holowil");

	std::string data_folder = "/data/holowil";
	
	initialize_data(data_folder);
	prepare(program);
	
	if (parse(program, argc, argv) != 0) {
		return 1;
	}

	try {
		run(program, data_folder);
	} catch (const ProgramException& err) {
		std::cerr << err.what() << std::endl;
		return 1;
	}

	return 0;
}


