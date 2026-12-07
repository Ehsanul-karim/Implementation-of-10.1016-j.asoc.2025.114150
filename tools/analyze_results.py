"""Day 7: tables and plots from the C++ results.

Usage:  python tools/analyze_results.py <results folder>      (e.g. results)
Reads <results>/<tag>/results.csv and convergence.csv for every tag (none, A1, A2, A3) and writes
  <results>/summary.csv            mean, std, best F and mean time per tag and instance, plus the paper's mean
  <results>/ablation.csv           mean F per instance, one column per tag (Table 15)
  <results>/<tag>_convergence.png  mean best F per iteration, one panel per instance (Figs. 13/14)
  <results>/<tag>_boxplot.png      F of the seeds per instance (Figs. 17/18)
"""
import math
import os
import sys

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd

# Mean F of GA_RG_HH in the paper (Tables 10 and 12). Fill in the rest from the PDF.
PAPER_MEAN = {11: -0.3742}
PAPER_STD = {}

root = sys.argv[1] if len(sys.argv) > 1 else "results"
tags = sorted(t for t in os.listdir(root) if os.path.isfile(os.path.join(root, t, "results.csv")))
if not tags:
    sys.exit("No <tag>/results.csv under " + root)

summaries = []
for tag in tags:
    res = pd.read_csv(os.path.join(root, tag, "results.csv"))
    conv = pd.read_csv(os.path.join(root, tag, "convergence.csv"))

    s = res.groupby("instance").agg(runs=("F", "size"), mean=("F", "mean"), std=("F", "std"),
                                     best=("F", "min"), seconds=("seconds", "mean")).reset_index()
    s.insert(0, "tag", tag)
    s["paper_mean"] = s["instance"].map(PAPER_MEAN)
    s["paper_std"] = s["instance"].map(PAPER_STD)
    # gap to the paper in units of the paper's std (empty where the paper's std is not filled in)
    s["gap_in_std"] = (s["mean"] - s["paper_mean"]) / s["paper_std"]
    summaries.append(s)

    # convergence: mean over seeds of the best F after each iteration
    instances = sorted(conv["instance"].unique())
    cols = min(5, len(instances))
    rows = math.ceil(len(instances) / cols)
    fig, axes = plt.subplots(rows, cols, figsize=(3.2 * cols, 2.6 * rows), squeeze=False)
    for ax, inst in zip(axes.flat, instances):
        curve = conv[conv["instance"] == inst].groupby("iteration")["best"].mean()
        ax.plot(curve.index, curve.values)
        ax.set_title("Instance %d" % inst, fontsize=9)
        ax.set_xlabel("iteration", fontsize=8)
        ax.set_ylabel("best F", fontsize=8)
    for ax in list(axes.flat)[len(instances):]:
        ax.axis("off")
    fig.tight_layout()
    fig.savefig(os.path.join(root, tag + "_convergence.png"), dpi=120)
    plt.close(fig)

    # box plot of the final F per instance
    fig, ax = plt.subplots(figsize=(max(4, 0.6 * len(instances)), 3.5))
    ax.boxplot([res[res["instance"] == i]["F"] for i in instances])
    ax.set_xticks(range(1, len(instances) + 1))
    ax.set_xticklabels([str(i) for i in instances])
    ax.set_xlabel("instance")
    ax.set_ylabel("F")
    ax.set_title("GA_RG_HH (" + tag + ")")
    fig.tight_layout()
    fig.savefig(os.path.join(root, tag + "_boxplot.png"), dpi=120)
    plt.close(fig)

summary = pd.concat(summaries)
summary.to_csv(os.path.join(root, "summary.csv"), index=False)
pd.set_option("display.width", 200)
print(summary.round(4).to_string(index=False))

if len(tags) > 1:
    ablation = summary.pivot(index="instance", columns="tag", values="mean")
    ablation.to_csv(os.path.join(root, "ablation.csv"))
    print("\nMean F per tag (ablation):")
    print(ablation.round(4).to_string())
