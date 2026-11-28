#!/bin/sh
# Week 40 smoke test: start the echo server, talk to it with the client,
# and compare the transcript with the one printed in the course notes.
set -u
cd "$(dirname "$0")/../week40_network_programming_with_sockets" || exit 1
make -s || exit 1

port=${PORT:-18080}
./echoserver "$port" > server.log 2>&1 &
server=$!
trap 'kill "$server" 2>/dev/null; rm -f server.log' EXIT

# wait until the server accepts connections
i=0
until ./echoclient localhost "$port" < /dev/null > /dev/null 2>&1; do
    i=$((i + 1))
    [ "$i" -ge 50 ] && { echo "::error title=week 40::server did not start"; cat server.log; exit 1; }
    sleep 0.1
done

fail=0

got=$(printf 'hello\nworld\nquit\n' | ./echoclient localhost "$port")
want=$(printf 'ready\n1: hello\n2: world\nbye')
if [ "$got" = "$want" ]; then
    echo "ok   transcript matches the notes"
else
    echo "::error title=week 40 transcript::expected ready / 1: hello / 2: world / bye"
    printf 'got:\n%s\n' "$got"
    fail=1
fi

got=$(head -c 100000 /dev/zero | tr '\0' 'x' | ./echoclient localhost "$port")
case "$got" in
    *"line too long"*) echo "ok   a line longer than the buffer is refused" ;;
    *) echo "::error title=week 40 long line::no 'line too long' reply"; printf 'got:\n%s\n' "$got"; fail=1 ;;
esac

if ./echoclient localhost 1 < /dev/null > /dev/null 2>&1; then
    echo "::error title=week 40 refused::connecting to a closed port did not fail"
    fail=1
else
    echo "ok   connecting to a closed port fails"
fi

exit "$fail"
