#pragma once

namespace acheron {
	namespace exceptions {
		class FileError : public std::runtime_error {
			using std::runtime_error::runtime_error;
		}
	}
}
