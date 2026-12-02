"""
Advent of Code scaffolding.

  python make.py 2026              Create a year folder (12 days by default)
  python make.py 2026 --days 25    Create a year folder with 25 days

From inside a year folder (the year is inferred from the folder name):
  python ../make.py get            Download today's real + example input
  python ../make.py get 7          Download day 7's real + example input
  python ../make.py b 7            Copy day_7a.c to day_7b.c

From anywhere, give the year explicitly:
  python make.py get 2026 7
  python make.py b 2026 7

Downloading input needs your adventofcode.com session cookie in .aoc_session
(repo root, git-ignored) or the AOC_SESSION environment variable.
Safe to re-run: existing non-empty files are never overwritten.
"""
import argparse
import html
import os
import re
import shutil
import sys
import urllib.error
import urllib.request
from datetime import datetime, timedelta, timezone

ROOT = os.path.dirname(os.path.abspath(__file__))
TEMPLATE = os.path.join(ROOT, "template.c")
SESSION_FILE = os.path.join(ROOT, ".aoc_session")
# AoC asks automated tools to identify themselves; add your contact info here if you like.
USER_AGENT = "Advent-of-Code input fetcher"
CONTACT_FILE = os.path.join(ROOT, ".aoc_contact")  # optional, git-ignored: contact info appended to USER_AGENT
AOC_TZ = timezone(timedelta(hours=-5))  # Puzzles unlock at midnight US Eastern (UTC-5)

# ./comp.sh 7 a        -> compile day_7a.c and run on the example input
# ./comp.sh 7 a real   -> compile day_7a.c and run on the real input
COMP_SH = 'gcc -o x.exe day_$1$2.c $([ "$3" = real ] && echo -DREAL) && ./x.exe\n'

# PowerShell equivalent: .\comp 7 a   /   .\comp 7 a real
COMP_PS1 = """param([string]$Day, [string]$Part, [string]$Mode)
$flags = @()
if ($Mode -eq 'real') { $flags += '-DREAL' }
gcc -o x.exe "day_$Day$Part.c" @flags
if ($LASTEXITCODE -eq 0) { .\\x.exe }
"""


def write_new(path, content):
    """Write a file only if it doesn't exist, or exists but is empty and we have content for it."""
    if os.path.exists(path) and (os.path.getsize(path) > 0 or not content):
        return False
    with open(path, "w", newline="\n") as f:
        f.write(content)
    return True


def infer_year():
    name = os.path.basename(os.getcwd())
    if re.fullmatch(r"\d{4}", name) and os.path.isdir(os.path.join(ROOT, name)):
        return name
    sys.exit("Can't infer the year: run this from inside a year folder, or pass the year.")


def today():
    now = datetime.now(AOC_TZ)
    if now.month != 12:
        sys.exit("It's not December: pass the day explicitly.")
    return now.day


def resolve(nums, day_optional):
    """Turn 0-2 positional numbers into (year, day)."""
    if len(nums) == 2:
        return str(nums[0]), nums[1]
    if len(nums) == 1:
        return infer_year(), nums[0]
    if len(nums) == 0 and day_optional:
        return infer_year(), today()
    sys.exit("Expected: [year] day")


# ---------- year scaffolding ----------

def make_year(year, days):
    year_dir = os.path.join(ROOT, year)
    input_dir = os.path.join(year_dir, "input")
    os.makedirs(input_dir, exist_ok=True)

    with open(TEMPLATE) as f:
        template = f.read()

    created = 0
    for day in range(1, days + 1):
        created += write_new(os.path.join(input_dir, f"day_{day}_input.txt"), "")
        created += write_new(os.path.join(input_dir, f"day_{day}_example_input.txt"), "")
        created += write_new(os.path.join(year_dir, f"day_{day}a.c"),
                             template.replace("{{DAY}}", str(day)))

    created += write_new(os.path.join(year_dir, "comp.sh"), COMP_SH)
    created += write_new(os.path.join(year_dir, "comp.ps1"), COMP_PS1)
    print(f"{year}: created {created} file(s), existing files left untouched.")


# ---------- part b ----------

def make_part_b(year, day):
    src = os.path.join(ROOT, year, f"day_{day}a.c")
    dst = os.path.join(ROOT, year, f"day_{day}b.c")
    if not os.path.exists(src):
        sys.exit(f"{src} not found.")
    if os.path.exists(dst):
        sys.exit(f"{dst} already exists, not overwriting.")
    shutil.copyfile(src, dst)
    print(f"Copied day_{day}a.c -> day_{day}b.c")


# ---------- input download ----------

def read_session():
    session = os.environ.get("AOC_SESSION")
    if not session and os.path.exists(SESSION_FILE):
        with open(SESSION_FILE) as f:
            session = f.read().strip()
    if not session:
        sys.exit("No session cookie: put it in .aoc_session (repo root) or set AOC_SESSION.")
    return session


def user_agent():
    if os.path.exists(CONTACT_FILE):
        with open(CONTACT_FILE) as f:
            contact = f.read().strip()
        if contact:
            return f"{USER_AGENT} - {contact}"
    return USER_AGENT


def fetch(url, session):
    req = urllib.request.Request(url, headers={
        "Cookie": f"session={session}",
        "User-Agent": user_agent(),
    })
    try:
        with urllib.request.urlopen(req) as resp:
            return resp.read().decode()
    except urllib.error.HTTPError as e:
        if e.code == 400:
            sys.exit("AoC rejected the session cookie (expired?): grab a fresh one from your browser.")
        if e.code == 404:
            sys.exit(f"{url} not found: is the puzzle unlocked yet?")
        raise


def extract_example(page):
    """The first <pre><code> block on the puzzle page is usually the example."""
    m = re.search(r"<pre><code>(.*?)</code></pre>", page, re.S)
    if not m:
        return None
    return html.unescape(re.sub(r"<[^>]+>", "", m.group(1)))


def get_input(year, day):
    unlock = datetime(int(year), 12, day, tzinfo=AOC_TZ)
    if datetime.now(AOC_TZ) < unlock:
        sys.exit(f"Day {day} of {year} isn't unlocked yet.")

    input_dir = os.path.join(ROOT, year, "input")
    os.makedirs(input_dir, exist_ok=True)
    real_path = os.path.join(input_dir, f"day_{day}_input.txt")
    ex_path = os.path.join(input_dir, f"day_{day}_example_input.txt")
    base = f"https://adventofcode.com/{year}/day/{day}"
    session = None

    # Only hit the server for files we don't have yet.
    if os.path.exists(real_path) and os.path.getsize(real_path) > 0:
        print(f"day_{day}_input.txt already present, skipped.")
    else:
        session = read_session()
        write_new(real_path, fetch(base + "/input", session))
        print(f"Saved day_{day}_input.txt")

    if os.path.exists(ex_path) and os.path.getsize(ex_path) > 0:
        print(f"day_{day}_example_input.txt already present, skipped.")
    else:
        session = session or read_session()
        example = extract_example(fetch(base, session))
        if example is None:
            print("No example block found on the puzzle page; paste it by hand.")
        else:
            write_new(ex_path, example)
            print(f"Saved day_{day}_example_input.txt (first code block on the page; check it):")
            print("    " + "\n    ".join(example.rstrip("\n").splitlines()[:10]))


# ---------- command line ----------

def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else None
    if cmd in ("b", "get"):
        parser = argparse.ArgumentParser(prog=f"make.py {cmd}")
        parser.add_argument("nums", type=int, nargs="*", metavar="[year] day")
        args = parser.parse_args(sys.argv[2:])
        year, day = resolve(args.nums, day_optional=(cmd == "get"))
        if cmd == "b":
            make_part_b(year, day)
        else:
            get_input(year, day)
    else:
        parser = argparse.ArgumentParser(description="Create an Advent of Code year folder.")
        parser.add_argument("year")
        parser.add_argument("--days", type=int, default=12)
        args = parser.parse_args()
        make_year(args.year, args.days)


if __name__ == "__main__":
    main()
