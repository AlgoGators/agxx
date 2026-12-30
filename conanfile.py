from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.scm import Git
import conan.errors


class agxxRecipe(ConanFile):
    name = "agxx"
    settings = "os", "compiler", "build_type", "arch"

    requires = "eigen/5.0.0"
    test_requires = "gtest/1.18.0"  # TODO make this optional downstream

    exports_sources = (
        "CMakeLists.txt",
        "src/*",
        "include/*",
        "cmake/*",
        "tests/*",
        "conanfile.py",
        "LICENSE",
        "README.md",
    )

    def layout(self):
        cmake_layout(self)

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        CMake(self).install()

    def package_info(self):
        self.cpp_info.libs = ["agxx"]
        self.cpp_info.set_property("cmake_file_name", "agxx")
        self.cpp_info.set_property("cmake_target_name", "agxx::agxx")
