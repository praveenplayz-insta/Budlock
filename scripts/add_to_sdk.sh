#!/bin/sh
# Usage: scripts/add_to_sdk.sh /path/to/OpenPineBuds
set -e
cd "$(dirname "$0")/.."
[ -d "$1/apps/common" ] || { echo "Give the OpenPineBuds folder"; exit 1; }
cp core/budlock.c core/budlock.h port/pinebuds/budlock_port.cpp "$1/apps/common/"
grep -q "BudLock includes" "$1/apps/common/Makefile" || printf "\n# BudLock includes\nsubdir-ccflags-y += -Iservices/bt_app -Iservices/resources\n" >> "$1/apps/common/Makefile"
echo "Copied. Build inside the SDK with ./build.sh"
