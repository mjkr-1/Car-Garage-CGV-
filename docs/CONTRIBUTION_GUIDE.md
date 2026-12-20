# Maintainer-friendly contribution notes

This upgrade is delivered as **additive files**. The root `cgv1.c` in the original repo is the existing original. `nightshift_ultimate.c` adds the enhanced application without deleting anything.

## Recommended PR title

`feat(cgv): add Nightshift v3 showroom, tuned drag race and sample outputs`

## Suggested PR description

### Summary
- Add full-featured night tuning garage from contributor-supplied C11/OpenGL edition.
- Add Street/Sport/Track selectable engine parameters and F1/F2/F3 build presets.
- Persist 402m race results and personal best locally; add PPM screenshot export.
- Provide screenshot gallery, build instructions, deterministic headless race test and CI workflow.

### Testing
- [x] Headless physics test compiled and executed with GCC.
- [x] v3 source passed syntax-only checking using OpenGL/GLUT symbol stubs.
- [ ] Full native OpenGL/GLUT binary build and interactive UI smoke test on macOS or Ubuntu.
- [ ] Screenshots generated from v3 GUI (current gallery shows supplied v2 baseline).

### Risk and compatibility
- Existing `cgv1.c` is untouched.
- Requires OpenGL/GLUT GUI libraries to run the interactive simulator.
- Outputs `.ppm`, `.csv`, `.txt` are generated in current working directory at runtime.

## Publish with your collaborator account

From the directory where you keep your GitHub clones:

```sh
git clone https://github.com/mjkr-1/Car-Garage-CGV-.git
cd Car-Garage-CGV-
git switch -c feature/garage-ultimate-enhancements
# Copy the extracted package files into this directory, without deleting cgv1.c.
make test
make  # Only on a computer with GLUT and OpenGL installed.
git add nightshift_ultimate.c race_physics.h tests Makefile README.md docs screenshots sample_outputs .github/workflows
# NOTE: The repository currently has no README; if one has since been added, reconcile first.
git commit -m "feat: add Nightshift v3 garage and drag simulation"
git push -u origin feature/garage-ultimate-enhancements
```

Then use GitHub's `Compare & pull request` button. The repository owner can merge after review.

If `git push` says `403`, confirm that you have collaborator Write access and that your authentication (SSH key or GitHub CLI session) belongs to the invited account. The ChatGPT GitHub app connection can have a more restricted installation than your personal Git credentials.
