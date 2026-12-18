#include "bin.h"
#include <windows.h>
#include <filesystem>

std::string binary_dir() {
	std::wstring buffer(MAX_PATH, L'\0');
	while (true) {
		DWORD len = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
		
		if (len == 0) {																						
			return "";
		}

		if (len < buffer.size()) {
			buffer.resize(len);
			return std::filesystem::path(buffer).parent_path().string();
		}

		buffer.resize(buffer.size() * 2);
	}
}

const std::string acheron::bin = binary_dir();

