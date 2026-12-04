# Contributing to the DMR vocoder

Thanks for helping. This vocoder runs in OpenDMR on radios people use on the air, and its quality is measured, not
guessed. The firmware's [CONTRIBUTING.md](https://github.com/va3bpf/OpenDMR/blob/develop/CONTRIBUTING.md) has the
general rules; these are the ones for this repository.

## 1. Issues help most

A clear report (what sounds wrong, with which radio or file) or a description of a fix is usually worth more to us
than a pull request, and we would rather have a good issue than an AI-generated pull request. A fix you found can be
sent as an issue with a sample diff; no pull request needed.

- A new feature or a change of the sound is agreed in an issue before anyone writes the code; a pull request for one
  nobody agreed on is closed.
- Something declined in a review stays out. Don't bring it back in another pull request.

## 2. Only tested pull requests

- Open a pull request only when it is tested as the README's [Workflows](README.en.md#workflows) say for what you
  changed: for the C code `sh c/build.sh` and `python c_eval.py`, PESQ before and after; for the decoder or encoder in
  the firmware, a build of OpenDMR with it on a radio and a listen over the air. Put the numbers in the description.
- A pull request without those tests is closed.
- Drafts are not reviewed, and a draft is closed automatically 7 days after it was opened. Open a new pull request
  when it is tested.
- Pull requests go to `develop`. `main` only takes the releases, merged by the maintainer; a pull request to `main`
  is closed automatically.
- One change per pull request, branched from the current `develop`.

## 3. Licence and sources

Contributions are accepted under this repository's licence ([LICENSE](LICENSE)). No vendor codec, no code from stock
firmware, nothing copied from projects with an incompatible licence; name the source of anything you ported.
