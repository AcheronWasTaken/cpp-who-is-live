#pragma once

namespace acheron {
	namespace exceptions {
		class ProgramException : public std::runtime_error {
			using std::runtime_error::runtime_error;
		};
		
		class FileError : public ProgramException {
			using ProgramException::ProgramException;
		};

		class InvalidData : public ProgramException {
			using ProgramException::ProgramException;
		};

		class BadResponse : public ProgramException {
			using ProgramException::ProgramException;
		};
	}
}
