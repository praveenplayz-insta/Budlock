# BudLock

Earbuds speak a one-time code before a new phone can take over.

**Status: experimental. Never run on real earbuds. Do not flash anything from this repo yet.**

## Works today
- `core/`: hardware-independent security logic in C
- `make test`: security rule tests
- `make sim && ./budlock_sim`: try it on a computer (Linux/macOS)

## PineBuds port (early)
`sh scripts/add_to_sdk.sh path/to/OpenPineBuds` copies the code into the SDK. It compiles there but does nothing on the buds yet.

## Not built yet
- Earbud port (first target: PineBuds Pro, on OpenPineBuds): implement the three `bl_hal` functions, the Bluetooth messages and touch-to-reject
- Android app
- Trusted-phone list

Ordinary earbuds with locked firmware cannot run this. Contributions with real hardware are welcome.
