"""Score history and the last Snake round, rendered with Matplotlib."""
from __future__ import annotations

import csv
from pathlib import Path

try:
    import matplotlib.pyplot as plt
except ModuleNotFoundError:
    print("Matplotlib n'est pas installe. Lancez : .venv/bin/python -m pip install matplotlib")
    raise SystemExit(1)

ROOT = Path(__file__).resolve().parent
HISTORY_FILE = ROOT / "snake_history.csv"
ROUND_FILE = ROOT / "snake_scores.dat"
OUTPUT_FILE = ROOT / "snake_report.png"


def read_history() -> tuple[list[int], list[int]]:
    rounds: list[int] = []
    scores: list[int] = []
    if HISTORY_FILE.exists():
        with HISTORY_FILE.open(newline="", encoding="utf-8") as source:
            for row in csv.DictReader(source):
                try:
                    rounds.append(int(row["game"]))
                    scores.append(int(row["score"]))
                except (KeyError, TypeError, ValueError):
                    continue
    return rounds, scores


def read_round() -> tuple[list[int], list[int]]:
    steps: list[int] = []
    scores: list[int] = []
    if ROUND_FILE.exists():
        for line in ROUND_FILE.read_text(encoding="utf-8").splitlines():
            values = line.split()
            if len(values) >= 2:
                try:
                    steps.append(int(values[0]))
                    scores.append(int(values[1]))
                except ValueError:
                    continue
    return steps, scores


def main() -> None:
    rounds, history = read_history()
    steps, progress = read_round()
    best = max(history, default=0)
    average = sum(history) / len(history) if history else 0
    latest = history[-1] if history else 0

    plt.style.use("dark_background")
    fig, (left, right) = plt.subplots(1, 2, figsize=(13, 6), gridspec_kw={"width_ratios": [1, 1.25]})
    fig.patch.set_facecolor("#08111f")
    for axis in (left, right):
        axis.set_facecolor("#101c2f")
        axis.tick_params(colors="#aabbd0")
        axis.xaxis.label.set_color("#aabbd0")
        axis.yaxis.label.set_color("#aabbd0")
        axis.title.set_color("#e2eaf5")
        for spine in axis.spines.values():
            spine.set_color("#31445e")
        axis.grid(True, color="#26384e", alpha=0.7, linewidth=0.8)
        axis.set_axisbelow(True)

    fig.suptitle("SNAKE  /  PLAYER REPORT", color="#e2eaf5", fontsize=18, fontweight="bold", y=0.97)
    fig.text(0.20, 0.89, f"GAMES  {len(history)}", color="#94a9c2", ha="center", fontsize=10)
    fig.text(0.50, 0.89, f"BEST  {best}", color="#a3e635", ha="center", fontsize=10, fontweight="bold")
    fig.text(0.80, 0.89, f"AVERAGE  {average:.1f}", color="#2dd4bf", ha="center", fontsize=10)

    left.set_title("SCORE BY GAME", pad=14)
    left.set_xlabel("Game")
    left.set_ylabel("Points")
    if rounds:
        bars = left.bar(rounds, history, color="#14b8a6", width=0.72, edgecolor="#5eead4", linewidth=0.7)
        if history:
            bars[-1].set_color("#a3e635")
        left.axhline(best, color="#facc15", linestyle="--", linewidth=1.2, label=f"Best: {best}")
        left.legend(frameon=False, labelcolor="#dbe7f4")
        left.set_xticks(rounds if len(rounds) <= 12 else rounds[:: max(1, len(rounds) // 10)])
    else:
        left.text(0.5, 0.5, "Play a round to build your history", color="#94a9c2", ha="center", va="center", transform=left.transAxes)

    right.set_title("LATEST ROUND", pad=14)
    right.set_xlabel("Score rewards")
    right.set_ylabel("Points")
    if progress:
        right.plot(steps, progress, color="#a3e635", marker="o", markersize=5, linewidth=2.5)
        right.fill_between(steps, progress, color="#14b8a6", alpha=0.17)
        right.scatter([steps[-1]], [progress[-1]], color="#fb7185", s=54, zorder=3)
        right.annotate(f"{progress[-1]} pts", (steps[-1], progress[-1]), xytext=(8, 9), textcoords="offset points", color="#f8fafc")
        right.set_xlim(left=0)
        right.set_ylim(bottom=0)
    else:
        right.text(0.5, 0.5, "No score data yet", color="#94a9c2", ha="center", va="center", transform=right.transAxes)

    fig.tight_layout(rect=(0.035, 0.04, 0.97, 0.84), w_pad=3)
    fig.savefig(OUTPUT_FILE, dpi=170, bbox_inches="tight", facecolor=fig.get_facecolor())
    print(f"Rapport enregistre : {OUTPUT_FILE}")
    plt.show()


if __name__ == "__main__":
    main()
