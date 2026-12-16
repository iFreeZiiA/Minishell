#!/bin/bash
# Lance toutes les batteries de tests et affiche un bilan.
# Usage : ./test_all_commands.sh [--valgrind]
# Les scripts créent et suppriment des fichiers : ils tournent dans un dossier
# temporaire, avec une copie de minishell.

ROOT=$(cd "$(dirname "$0")" && pwd)
if [ ! -x "$ROOT/minishell" ]; then
	echo "minishell est introuvable : lancez d'abord make" >&2
	exit 1
fi
WORK=$(mktemp -d) || exit 1
trap 'rm -rf "$WORK"' EXIT
cp "$ROOT"/minishell "$ROOT"/*.sh "$WORK" && cd "$WORK" || exit 1
FAILED=0

report() {
	if [ "$2" -eq 0 ]; then
		printf '  OK     %s\n' "$1"
	else
		printf '  ÉCHEC  %s\n' "$1"
		tail -n 30 "$3"
		FAILED=$((FAILED + 1))
	fi
}

# Les scripts sortent toujours avec 0 : le verdict se lit dans leur bilan.
check() {
	bash "$1" </dev/null 2>&1 | sed 's/\x1b\[[0-9;]*m//g' >"$1.log"
	grep -Eq "$2" "$1.log"
	report "$1" $? "$1.log"
}

echo "Batteries de tests minishell"
python3 "$ROOT/tests/run_tests.py" "$@" >run_tests.log 2>&1
report "tests/run_tests.py $*" $? run_tests.log
check compare_bash_minishell.sh "Comportements différents: 0$"
check test_strict_comparison.sh "Tests échoués: 0$"
check tests_crash_candidates.sh "Tests avec problèmes: 0$"
check tests_crash_candidates2.sh "Tests avec problèmes: 0$"
check debug_crash_hunter.sh "Crashes: 0$"
check test_sigquit_advanced.sh "Exit code du minishell: 131$"

# crash_hunter lance "sleep 10" et "yes" : ces deux dépassements sont voulus.
bash crash_hunter.sh </dev/null 2>&1 | sed 's/\x1b\[[0-9;]*m//g' >hunter.log
! grep -q "CRASH SUCCESSFUL" hunter.log && [ "$(grep -c TIMEOUT hunter.log)" -le 2 ]
report crash_hunter.sh $? hunter.log

echo "Batteries en échec : $FAILED"
[ "$FAILED" -eq 0 ]
