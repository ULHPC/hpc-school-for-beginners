# Watching your job with `htop`

`htop` shows you, live, what is running on a machine and how much CPU and memory each
program uses. On a shared system, it is the easiest way to see **what your job is
actually using** — which is exactly what you need to know to request the right amount
of resources later.

## Start it

```bash
htop
```

If your job runs on a compute node, open `htop` on that same node (for example from an
interactive session on it). Quit any time with `q` (or `F10`).

## The screen

At the top you see one bar per CPU core, and two meters for overall CPU use and memory
use. Below is the list of processes. The columns that matter most:

| Column | What it tells you |
|---|---|
| `USER`   | who owns the process (there are many users on the machine!) |
| `PID`    | the process number |
| `%CPU`   | how much CPU it uses. **100% = one full core.** 400% = four cores. |
| `MRES` / `RES` | how much real memory the process uses (this is the number to watch) |

A few useful keys:

| Key | What it does |
|---|---|
| `F4` | filter: type part of your user name or job name to only see matching lines |
| `u`  | show only the processes of one user (yours!) |
| `F6` | sort by a column — choose `PERCENT_MEM` or `PERCENT_CPU` |
| `F5` | tree view: shows which processes were started by which (your job is often a parent with children) |
| arrows | move around |

## Find *your* process

The machine is shared, so you see everyone's processes. Do this:

1. Press `u`, select your user name.
2. Or press `F4` and type the name of your program (e.g. `stress-ng`, `python`, ...).
3. If you launched a script, press `F5` (tree) so you can see the script **and** the
   programs it started as one group.

Tip: the numbers bounce around. What matters is the **highest value your process
reaches** over time, not the current one.

## How much CPU to request?

- Watch `%CPU`. Divide by 100: that's the number of cores you are really using.
- If the value stays around **100%**, your program is single-threaded: requesting more
  cores will **not** make it faster.
- If it goes up to **800%**, it uses about 8 cores — request 8.
- If your program claims many cores but `%CPU` stays low, it may be waiting for data
  rather than computing: fewer cores might be enough.

## How much memory to request?

- Watch the `MRES` (or `RES`) column of **your** process, in megabytes.
- Let your program run through a representative part of the work and note the **peak**
  value.
- Request that peak **plus some margin** (around 20%) to be safe.

## A recipe before your job campaign

1. Run your program once on a small test case (`monitor/stress.sh` is an artificial
   example you can practice on).
2. While it runs, open `htop`, filter to your user (`u`), and note the peak `%CPU` and
   peak `MRES`.
3. Request: cores ≈ peak `%CPU` / 100, memory ≈ peak `MRES` × 1.2.
4. Don't over-request: requesting 128 cores for a job that uses 1 core just blocks
   other users and makes you wait longer in the queue.
