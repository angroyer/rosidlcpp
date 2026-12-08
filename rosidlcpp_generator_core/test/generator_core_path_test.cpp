// Copyright 2026
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <utility>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <rosidlcpp_generator_core/generator_base.hpp>
#include <rosidlcpp_generator_core/generator_utils.hpp>

TEST(GeneratorCoreTest, NamespacedCTypeUsesUnquotedNames) {
  const nlohmann::json type = {{"namespaces", {"example", "msg"}}, {"name", "Sample"}};
  EXPECT_EQ(rosidlcpp_core::type_to_c_typename(type), "example__msg__Sample");
}

TEST(GeneratorCoreTest, NonAsciiTemplateStartsWithUtf8Bom) {
  const std::filesystem::path output = "generator_core_bom_test.txt";
  rosidlcpp_core::GeneratorEnvironment environment;
  environment.set_output_path(".");
  environment.write_template(environment.parse("caf\xc3\xa9"), nlohmann::json::object(), output.string(), true);

  std::ifstream input(output, std::ios::binary);
  const std::string contents{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
  input.close();
  std::filesystem::remove(output);
  EXPECT_EQ(contents.substr(0, 3), "\xef\xbb\xbf");
  EXPECT_NE(contents.find("caf\xc3\xa9"), std::string::npos);
}

TEST(GeneratorCoreTest, ParsesWindowsAndPosixPathTuples) {
  const std::filesystem::path file = "generator_core_arguments_test.json";
  const nlohmann::json args = {
      {"package_name", "example"},
      {"output_dir", "output"},
      {"idl_tuples", {"C:/workspace/idl:msg/Sample.idl", "D:\\workspace\\idl:msg/Other.idl", "/workspace/idl:msg/Posix.idl"}},
      {"type_description_tuples", {"msg/Sample.idl:C:/build/Sample.json"}},
      {"include_paths", {"std_msgs:C:/ros/share/std_msgs", "x:/opt/ros/share/x"}},
  };
  {
    std::ofstream output(file);
    output << args;
  }
  const auto parsed = rosidlcpp_core::parse_arguments(file.string());
  std::filesystem::remove(file);

  ASSERT_EQ(parsed.idl_tuples.size(), 3u);
  EXPECT_EQ(parsed.idl_tuples[0], std::make_pair(std::string("C:/workspace/idl"), std::string("msg/Sample.idl")));
  EXPECT_EQ(parsed.idl_tuples[1], std::make_pair(std::string("D:\\workspace\\idl"), std::string("msg/Other.idl")));
  EXPECT_EQ(parsed.idl_tuples[2], std::make_pair(std::string("/workspace/idl"), std::string("msg/Posix.idl")));
  ASSERT_EQ(parsed.type_description_tuples.size(), 1u);
  EXPECT_EQ(parsed.type_description_tuples[0].second, "C:/build/Sample.json");
  ASSERT_EQ(parsed.include_paths.size(), 2u);
  EXPECT_EQ(parsed.include_paths[0].second, "C:/ros/share/std_msgs");
  EXPECT_EQ(parsed.include_paths[1], std::make_pair(std::string("x"), std::string("/opt/ros/share/x")));
}
