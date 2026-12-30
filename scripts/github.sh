#!/usr/bin/env bash
# Explicit opt-in. This helper never runs in the build or in GitHub Actions.
set -euo pipefail
cd "$(dirname "$0")/.."
name=fidayda-robot-seymenler
version=v1.0.0
if [[ "$#" != 1 || "$1" != "--private" ]]; then
  echo "Use bash scripts/github.sh --private to create a new private GitHub repository."
  exit 2
fi
if ! command -v gh >/dev/null || ! command -v git >/dev/null; then
  echo "Git and GitHub CLI are required." >&2
  exit 1
fi
if ! gh auth status --hostname github.com >/dev/null 2>&1; then
  echo "Sign in first with gh auth login --hostname github.com" >&2
  exit 1
fi
owner=$(gh api --hostname github.com user --jq .login)
[[ -n "$owner" ]] || exit 1
export GH_HOST=github.com
# An extracted ZIP has no Git history. Only stage this release's file list.
if [[ ! -e .git ]]; then
  if git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
    echo "Extract this ZIP outside another Git repository." >&2
    exit 1
  fi
  git init -b main
  git add .clang-format .editorconfig .gitattributes .gitignore .github/workflows/verify.yml \
    Makefile README.md README.en.md CHANGELOG.md CITATION.cff requirements.txt \
    docs/credits.md docs/production.md docs/media/{ankara.jpg,preview.mp4,fidayda.gif} \
    src/{film.cpp,baglama.hpp,dancers.hpp,render.hpp,stage.hpp,ulus.hpp} \
    assets/{cue.dat,Fidayda.flac,Fidayda.srt,Fidayda.ass} \
    audio/{mix,phon,saz,score,vocals}.py scripts/{render,audio,github}.sh \
    tests/{check,test_project}.py
  git update-index --chmod=+x scripts/{audio,github,render}.sh
  git -c user.name="$owner" -c user.email="$owner@users.noreply.github.com" \
    commit -m 'Fidayda · Robot Seğmenler 1.0.0'
  git tag "$version"
fi
[[ $(git branch --show-current) == main ]] || { echo "Switch to main first." >&2; exit 1; }
[[ -z $(git status --porcelain) ]] || { echo "Review uncommitted files first." >&2; exit 1; }
git rev-parse --verify --quiet "refs/tags/$version" >/dev/null || { echo "Release tag not found." >&2; exit 1; }
if git remote get-url github >/dev/null 2>&1; then
  echo "The github remote already exists. Inspect it with git remote -v." >&2
  exit 1
fi
# Keep a local bundle's origin untouched. Use HTTPS through the active gh session.
gh repo create "$owner/$name" --private \
  --description 'Fidayda • Three robot seğmen, a CPU-rendered Ankara stage and synthesized Turkish folk music in C++ and Python.'
git remote add github "https://github.com/$owner/$name.git"
git -c credential.https://github.com.helper='!gh auth git-credential' \
  push --atomic --set-upstream github main "refs/tags/$version"
gh repo view "$owner/$name" --json url --jq .url
