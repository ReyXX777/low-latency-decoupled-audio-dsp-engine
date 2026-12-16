#pragma once
#include <string>
namespace rae {
struct Result { bool ok = true; std::string error; static Result Ok(){return {true,""};} static Result Fail(const std::string& e){return {false,e};} };
} // namespace rae
