from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps


class agxxRecipe(ConanFile):
    name = "agxx"
    version = "0.1.0"
    settings = "os", "compiler", "build_type", "arch"

    requires = "eigen/5.0.0"
    test_requires = "gtest/1.18.0"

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

    def exports_sources(self):
        return (
            "CMakeLists.txt",
            "cmake/**",
            "include/**",
            "src/**",
            "apps/**",
            "tests/**",
        )

    def package(self):
        CMake(self).install()

    def package_info(self):
        self.cpp_info.set_property("cmake_file_name", "agxx")
        self.cpp_info.set_property("cmake_target_name", "agxx::agxx")
