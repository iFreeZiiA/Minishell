#!/usr/bin/env python3
"""Compares minishell with bash (stdout and exit status).

Usage: python3 tests/run_tests.py [--valgrind]
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

SHELL = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..",
                     "minishell")
ENV = {"PATH": "/usr/bin:/bin", "HOME": "/tmp", "USER": "u", "TERM": "dumb"}
SUPPRESSIONS = "".join(
    "{\n %s\n Memcheck:Leak\n match-leak-kinds: all\n ...\n fun:%s\n}\n"
    % (name, name) for name in ("readline", "add_history"))

# One case per line; "\n" separates the commands of a case.
CASES = r'''
echo hello world
echo -nnn -n a -n
echo "a   b" 'c   d'
echo $HOME "$USER" '$HOME'
echo a"b"'c'$USER
echo "'$USER'" "a | b && c > d ( )"
echo ''"" '' $NOPE end
export A='x   y'\necho a$A"$A"b
export A=1\nexport A+=2\necho $A
export Z="a  b"\necho $Z\necho "$Z"
export C="ls -a"\n$C
export A="*"\necho $A | wc -w
export 1A=2\necho $?
export A\nexport | grep ' A'
export A=1 B=2\nunset A B\necho "$A$B"
pwd
cd /tmp\npwd
cd /tmp\ncd -\npwd
unset HOME\ncd\necho $?
cd /nonexistent\necho $?
cd a b\necho $?
env | grep ^USER
nosuchcmd\necho $?
/tmp\necho $?
./nofile\necho $?
/bin/ls/x\necho $?
unset PATH\nls\necho $?
exit 42
exit abc
exit 1 2\necho $?
exit -1
false\nexit
exit 3 | cat\necho $?
echo a | cat | cat | wc -c
yes | head -n 2
cat | cat | ls
cat /dev/null | exit 5\necho $?
export X=1 | cat\necho "[$X]"
cat < in > out\ncat out
echo a > o\necho b >> o\ncat o
> empty\nls empty
echo hi > a > b\ncat a\ncat b
< in > o cat\ncat o
cat < nofile\necho $?
export V="a b"\necho x > $V\necho $?
cat << EOF\nhello $USER $?\nEOF
cat << "EOF"\nhello $USER\nEOF
cat << A << B\n1\nA\n2\nB
cat << A && cat << B\n1\nA\n2\nB
cat << EOF | wc -l\na\nb\nEOF
<< E cat > o\nz\nE\ncat o
true && echo yes || echo no
false && echo yes || echo no
(false || echo x) && echo y | cat -e
(echo a && echo b) | wc -l
(echo a && echo b) > o\ncat o
(cat) << E\nh $USER\nE
(exit 3)\necho $?
true && exit 3\necho no
echo *
echo *.c
echo "*" '*'.c zz*
|
| ls\necho $?
echo >\necho $?
ls &&
()\necho $?
(echo a) b\necho $?
echo "unterminated
echo .*
mkdir d\ncd d\nrm -r ../d\npwd
mkdir p q\necho '#!/bin/sh' > p/c\necho 'echo one' >> p/c\necho '#!/bin/sh' > q/c\necho 'echo two' >> q/c\nchmod +x p/c q/c\nexport PATH=p:q\nc\nexport PATH=q:p\nc
'''


def fresh_directory():
    path = tempfile.mkdtemp()
    for name, content in (("in", "1\n2\n"), ("a.c", "")):
        with open(os.path.join(path, name), "w") as file:
            file.write(content)
    return path


def run(command, script):
    directory = fresh_directory()
    try:
        result = subprocess.run(command, input=script.encode(), env=ENV,
                                cwd=directory, capture_output=True,
                                timeout=60)
        return result.returncode, result.stdout.replace(directory.encode(),
                                                        b".")
    except subprocess.TimeoutExpired:
        return "timeout", b""
    finally:
        shutil.rmtree(directory, ignore_errors=True)


def memory_errors(script):
    """Returns the valgrind logs reporting errors, leaks or open files."""
    with tempfile.TemporaryDirectory() as logs:
        suppressions = os.path.join(logs, "rl.supp")
        with open(suppressions, "w") as file:
            file.write(SUPPRESSIONS)
        run(["valgrind", "--leak-check=full", "--track-fds=yes",
             "--suppressions=" + suppressions,
             "--log-file=" + os.path.join(logs, "vg.%p"), SHELL], script)
        bad = []
        for name in os.listdir(logs):
            if not name.startswith("vg."):
                continue
            with open(os.path.join(logs, name), errors="replace") as file:
                log = file.read()
            leaks = re.search(r"(definitely|indirectly|possibly) lost: [1-9]",
                              log)
            errors = re.search(r"ERROR SUMMARY: [1-9]", log)
            descriptors = any(
                "Open file descriptor" in block and "inherited" not in block
                and "vg." not in block
                for block in re.split(r"==\d+== \n", log))
            if leaks or errors or descriptors:
                bad.append(log)
        return bad


def main():
    valgrind = "--valgrind" in sys.argv[1:]
    cases = [c.replace("\\n", "\n") for c in CASES.strip("\n").split("\n")]
    failures = 0
    for case in cases:
        script = case + "\n"
        expected = run(["bash"], script)
        actual = run([SHELL], script)
        leaked = valgrind and memory_errors(script)
        if expected != actual or leaked:
            failures += 1
            print("FAIL %r\n  bash:      %r\n  minishell: %r"
                  % (case, expected, actual))
            if leaked:
                print(leaked[0])
    print("%d/%d passed" % (len(cases) - failures, len(cases)))
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
