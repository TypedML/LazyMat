#!/usr/bin/env python3
"""Package-contract tests: install export and CPack archive.

The test builds the project once, installs it into a scratch prefix, builds a
tiny consumer against LazyMat::lazymat, and inspects the TGZ packaging output.
"""

import shutil
import subprocess
import tarfile
import tempfile
import unittest
from pathlib import Path


class PackageContractTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.root = Path(__file__).resolve().parents[2]
        cls.scratch = Path(tempfile.mkdtemp(prefix="lazymat-package-contract-"))
        cls.build_dir = cls.scratch / "build"
        cls.prefix = cls.scratch / "prefix"
        cls._prepared = False

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.scratch, ignore_errors=True)

    @classmethod
    def run_cmake(cls, *arguments, cwd=None):
        result = subprocess.run(
            ["cmake", *arguments], capture_output=True, text=True, cwd=cwd
        )
        if result.returncode != 0:
            raise AssertionError(
                f"cmake {' '.join(arguments)} failed:\n{result.stdout}\n{result.stderr}"
            )
        return result

    @classmethod
    def prepare_install(cls):
        if cls._prepared:
            return
        cls.run_cmake(
            "-S",
            str(cls.root),
            "-B",
            str(cls.build_dir),
            "-DCMAKE_BUILD_TYPE=Release",
            "-DLAZYMAT_CXX_STANDARD=17",
            "-DLAZYMAT_BUILD_TESTS=OFF",
        )
        cls.run_cmake("--build", str(cls.build_dir), "--parallel")
        cls.run_cmake("--install", str(cls.build_dir), "--prefix", str(cls.prefix))
        cls._prepared = True

    def test_install_export_builds_a_consumer(self):
        self.prepare_install()

        self.assertTrue((self.prefix / "include/lazymat/LazyMatrix.hpp").is_file())
        self.assertTrue(
            (self.prefix / "lib/cmake/LazyMat/LazyMatTargets.cmake").is_file()
        )

        consumer = self.scratch / "consumer"
        consumer.mkdir(exist_ok=True)
        (consumer / "CMakeLists.txt").write_text(
            "cmake_minimum_required(VERSION 3.20)\n"
            "project(Consumer LANGUAGES CXX)\n"
            "find_package(LazyMat REQUIRED)\n"
            "add_executable(consumer main.cpp)\n"
            "target_link_libraries(consumer PRIVATE LazyMat::lazymat)\n"
        )
        (consumer / "main.cpp").write_text(
            "#include <LazyMatrix.hpp>\n"
            "int main() { lm::Matrix<int, 1, 1> m; m(0, 0) = 1; return m(0, 0); }\n"
        )

        self.run_cmake(
            "-S",
            str(consumer),
            "-B",
            str(consumer / "build"),
            f"-DCMAKE_PREFIX_PATH={self.prefix}",
        )
        self.run_cmake("--build", str(consumer / "build"), "--parallel")

    def test_cpack_tgz_contains_runtime_headers_and_config(self):
        self.prepare_install()
        result = subprocess.run(
            ["cpack", "-G", "TGZ", "-C", "Release"],
            cwd=self.build_dir,
            capture_output=True,
            text=True,
        )
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

        archives = list(self.scratch.glob("build/*.tar.gz"))
        self.assertEqual(len(archives), 1, "CPack did not produce exactly one TGZ")

        with tarfile.open(archives[0]) as archive:
            names = archive.getnames()

        for suffix in (
            "bin/LazyMat",
            "include/lazymat/LazyMatrix.hpp",
            "lib/cmake/LazyMat/LazyMatTargets.cmake",
        ):
            self.assertTrue(
                any(name.endswith(suffix) for name in names),
                f"{suffix} missing from {archives[0].name}",
            )


if __name__ == "__main__":
    unittest.main(verbosity=2)
