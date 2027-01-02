# Bundled cabinet IRs: Jester's Emerald Pack

_Approved by the owner 2027-01-02._

**Why:** real cabinets out of the box, without looking for a WAV first. These are the six IRs
Model 51 X ships. Provenance and licence (CC0): `resources/ir/emerald/LICENCE.md`.

## Approaches

| Way | Trade-off |
|---|---|
| **IR_INDEX 27–32 (picked)** | Saved projects and host automation keep working; 26 user slots instead of 32 |
| Extend the range to 38 | Keeps 32 user slots, but rescales host automation, which is stored as 0..1 |
| Copy them into each project's user list | Simple, but bloats every saved project, and old projects never get them |

## Design

- `IR_INDEX` keeps its range, 0–32. 0 = built-in cab, 1–26 = the user's IRs, 27–32 = Emerald 01–06.
- New loads stop at 26 user IRs. A project saved with more keeps them all: a user IR on a number
  from 27 up wins over the factory IR there, which is then not listed.
- One function, `irForIndex()`, decides which IR a number means; the engine and the panel both use it.
- The 48 kHz files are embedded unaltered and read through the same code as a user's file, so the
  8192-sample cap, the tail fade and the level match apply. The cut tail is 50 dB or more below
  the whole IR's energy.
- Order in the panel: built-in cab, Emerald 01–06, then the user's IRs. They are not saved in projects.
- The default stays the built-in cab: the tone lock is untouched.
- The eight synthetic placeholder IRs (`IRLibrary.h`) go.

## Not in scope

Category tabs, removing an IR, changing the default cab.

## Steps

1. Failing tests: pack contents, number mapping, old projects, save/restore, automation, panel order.
2. `FactoryIRs.h/.cpp`, `irForIndex()`, the 26-slot cap; remove the placeholders.
3. Editor and panel; docs, credits, changelog; `scripts/verify.sh`.
