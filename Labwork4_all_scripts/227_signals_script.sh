#!/bin/bash

LOG=/tmp/227_signal_test.log
trap 'echo "$(date +%T) [TRAP] SIGINT получен, завершаюсь" >> "$LOG"; exit 0' INT
trap 'echo "$(date +%T) [TRAP] SIGTERM получен, завершаюсь" >> "$LOG"; exit 0' TERM
trap 'echo "$(date +%T) [TRAP] SIGKILL получен, завершаюсь" >> "$LOG"; exit 0' KILL
trap 'echo "$(date +%T) [TRAP] EXIT выполняется (код $?)" >> "$LOG"' EXIT

echo "$(date +%T) [START] PID=$$" >> "$LOG"

while true; do
    echo "$(date +%T) [WORK] тик" >> "$LOG"
    sleep 2
done