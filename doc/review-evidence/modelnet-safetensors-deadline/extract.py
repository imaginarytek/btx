"""Extract the production adapter supervisor without altering its body."""
from pathlib import Path
import sys

source, destination, side = sys.argv[1:]
text = Path(source).read_text()
launcher = text[text.index("void CloseWorkerDescriptors()"):text.index("// A worker PID")]
launcher += text[text.index("bool RunGenerateAdapter("):text.index("bool RunLlamaGenerate(")]
assert launcher.count("bool RunGenerateAdapter(") == 1
argv = "argv[1], argv[2], prompt, 4, "
if side == "candidate":
    assert "art.format == GenerateFormat::SafeTensors, gen, err" in text
    argv += 'std::string_view(argv[4]) == "safetensors", '
else:
    assert side == "stock"
    assert "checkout, prompt, max_new, gen, err)" in text
argv += "reply, error"
headers = """#include <util/fs.h>
#include <util/strencodings.h>
#include <util/subprocess.h>
#include <univalue.h>
#include <chrono>
#include <iostream>
#include <poll.h>
#include <fcntl.h>
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#ifdef __linux__
#include <sys/prctl.h>
#endif
"""
main = """
UniValue observe(char** argv, const std::string& prompt)
{
    const auto start = std::chrono::steady_clock::now();
    UniValue reply;
    std::string error;
    const bool ok = RunGenerateAdapter(ARGUMENTS);
    UniValue result(UniValue::VOBJ);
    result.pushKV("ok", ok);
    result.pushKV("elapsed_ms", std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - start).count());
    if (ok) result.pushKV("reply", reply);
    else result.pushKV("error", error);
    return result;
}

int main(int argc, char** argv)
{
    if (argc != 5 && argc != 6) return 2;
    std::signal(SIGPIPE, SIG_IGN);
    auto result = observe(argv, argv[3]);
    if (argc == 6) {
        setenv("BTX_FIXTURE_TRACE", argv[5], 1);
        result.pushKV("same_process_retry", observe(argv, "quick"));
    }
    std::cout << result.write() << '\\n';
    return 0;
}
"""
Path(destination).write_text(headers + launcher + main.replace("ARGUMENTS", argv))
