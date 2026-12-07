"""Replay the known control and every judged answer without touching the real Proofs/."""
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory(prefix="pg-word-replay-") as tmp:
    work = Path(tmp) / "goal"
    shutil.copytree(root, work, ignore=shutil.ignore_patterns(".git", ".lake", "__pycache__", "judge_jobs.json", "*.log"))
    proof = work / "Proofs" / "echols_38.lean"
    proof.parent.mkdir(exist_ok=True)
    reference = work / "reference" / "proofs" / proof.name
    def judge():
        subprocess.run([sys.executable, "tools/selfcheck.py"], cwd=work, check=True)
    if proof.exists() and proof.read_bytes() != reference.read_bytes():
        judge()
    shutil.copyfile(reference, proof)
    judge()
