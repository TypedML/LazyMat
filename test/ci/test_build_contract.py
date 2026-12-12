#!/usr/bin/env python3
"""Build-contract tests for the CMake configuration.

These tests exercise the contract from the outside, exactly like CI does:
configure the project in a scratch tree and inspect the resulting cache and
compile commands. A single fixture owns the scratch directory and caches each
probe, so scenarios stay independent and cheap.
"""

import functools
import json
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path


def for_each(*values):
    """Parameterise a test method over values (decorator, no extra dependency)."""

    def decorate(test):
        @functools.wraps(test)
        def wrapper(self):
            for value in values:
                with self.subTest(value=value):
                    test(self, value)

        return wrapper

    return decorate


class BuildContractTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.root = Path(__file__).resolve().parents[2]
        cls.scratch = Path(tempfile.mkdtemp(prefix="lazymat-build-contract-"))
        cls._probes = {}

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.scratch, ignore_errors=True)

    @classmethod
    def configure(cls, name, **options):
        """Configure once per scenario and cache the result."""
        if name in cls._probes:
            return cls._probes[name]

        build_dir = cls.scratch / name
        command = [
            "cmake",
            "-S",
            str(cls.root),
            "-B",
            str(build_dir),
            "-DCMAKE_BUILD_TYPE=Release",
            "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON",
            "-DLAZYMAT_BUILD_TESTS=OFF",
        ]
        command.extend(f"-D{key}={value}" for key, value in options.items())
        result = subprocess.run(command, capture_output=True, text=True)
        cls._probes[name] = (result, build_dir)
        return cls._probes[name]

    @classmethod
    def successful_probe(cls, name, **options):
        result, build_dir = cls.configure(name, **options)
        if result.returncode != 0:
            raise AssertionError(
                f"configure {name} failed:\n{result.stdout}\n{result.stderr}"
            )
        return build_dir

    @staticmethod
    def cache_value(build_dir, key):
        pattern = re.compile(rf"^{re.escape(key)}:[^=]*=(.*)$")
        for line in (build_dir / "CMakeCache.txt").read_text().splitlines():
            match = pattern.match(line)
            if match:
                return match.group(1)
        raise AssertionError(f"{key} missing from CMakeCache.txt")

    @staticmethod
    def compile_tokens(build_dir):
        commands = json.loads((build_dir / "compile_commands.json").read_text())
        tokens = []
        for entry in commands:
            tokens.extend(entry["command"].split())
        return tokens

    @for_each("17", "20", "23")
    def test_supported_standard_uses_exact_iso_mode(self, standard):
        build_dir = self.successful_probe(
            f"standard-{standard}", LAZYMAT_CXX_STANDARD=standard
        )

        self.assertEqual(
            self.cache_value(build_dir, "LAZYMAT_CXX_STANDARD"), standard
        )

        standard_tokens = [
            token
            for token in self.compile_tokens(build_dir)
            if token.startswith("-std=")
        ]
        self.assertTrue(standard_tokens, "no -std= flag reached the compiler")
        for token in set(standard_tokens):
            self.assertNotIn("gnu++", token)
            if standard == "23":
                self.assertIn(token, {"-std=c++23", "-std=c++2b"})
            else:
                self.assertEqual(token, f"-std=c++{standard}")

    def test_default_standard_is_cxx17(self):
        build_dir = self.successful_probe("default-standard")

        self.assertEqual(
            self.cache_value(build_dir, "LAZYMAT_CXX_STANDARD"), "17"
        )

    @for_each("14", "26", "")
    def test_invalid_standard_fails_configure(self, standard):
        result, _ = self.configure(f"invalid-{standard or 'empty'}", LAZYMAT_CXX_STANDARD=standard)

        self.assertNotEqual(result.returncode, 0)
        self.assertIn(
            "LAZYMAT_CXX_STANDARD must be 17, 20, or 23", result.stderr + result.stdout
        )

    def test_werror_promotes_warnings_only_when_enabled(self):
        with_werror = self.successful_probe(
            "werror-on", LAZYMAT_WERROR="ON", LAZYMAT_CXX_STANDARD="17"
        )
        without_werror = self.successful_probe(
            "werror-off", LAZYMAT_WERROR="OFF", LAZYMAT_CXX_STANDARD="17"
        )

        self.assertIn("-Werror", self.compile_tokens(with_werror))
        self.assertNotIn("-Werror", self.compile_tokens(without_werror))

    def test_asan_is_opt_in(self):
        with_asan = self.successful_probe(
            "asan-on", LAZYMAT_ENABLE_ASAN="ON", LAZYMAT_CXX_STANDARD="17"
        )
        without_asan = self.successful_probe("asan-off", LAZYMAT_CXX_STANDARD="17")

        self.assertIn("-fsanitize=address", self.compile_tokens(with_asan))
        self.assertNotIn("-fsanitize=address", self.compile_tokens(without_asan))

    def test_warning_contract_is_always_applied(self):
        build_dir = self.successful_probe("warnings-default", LAZYMAT_CXX_STANDARD="17")
        tokens = self.compile_tokens(build_dir)

        for flag in (
            "-Wall",
            "-Wextra",
            "-Wpedantic",
            "-Wshadow",
            "-Wnon-virtual-dtor",
            "-Wold-style-cast",
            "-Wcast-align",
        ):
            self.assertIn(flag, tokens)


if __name__ == "__main__":
    unittest.main(verbosity=2)
