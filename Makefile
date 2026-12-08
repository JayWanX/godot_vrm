.PHONY: test format lint check

# 本模块是 Godot 原生 C++ 引擎模块，随引擎一同编译，不能独立构建。
# 编译方式：把本目录放到引擎的 custom_modules（或 modules/）下，然后从引擎源码根执行
#   scons platform=<平台> target=<editor|template_debug|template_release>
# 或由 CI 按 .github/ci-contract.json 的 build.modules 声明注入后构建。

test:
	godot --headless -s tests/test_runner.gd

format:
	find src/ -name "*.cpp" -o -name "*.h" | xargs -r clang-format -i
	find addons/ tests/ -name "*.gd" | xargs -r gdformat --use-spaces=4

lint:
	find src/ -name "*.cpp" -o -name "*.h" | xargs -r clang-format --dry-run --Werror
	find addons/ tests/ -name "*.gd" | xargs -r gdformat --check
	gdlint addons/ tests/

check: format lint test
