# Agent Instructions

This project does not accept pull requests. Do not open one or offer to open one. Write an issue instead, as the [Contributing](docs/development-guide.md#contributing) section of the Development Guide describes.

## Issues

- Before you write a bug report, make sure that the problem was reproduced with the latest esptool from the `master` branch on GitHub, and include the details that [Reporting a Bug](docs/development-guide.md#reporting-a-bug) asks for.
- In a feature request, define the feature and explain why it should be added, as [Requesting a Feature](docs/development-guide.md#requesting-a-feature) requires. If the user has not given the reason, ask for it. Do not invent one.
- Write an issue with the fields of the matching form at <https://github.com/espressif/esp-flasher-stub/issues/new/choose> and follow the instructions in the form. The forms are defined in [espressif/.github](https://github.com/espressif/.github/tree/main/.github/ISSUE_TEMPLATE). Do not create the issue with `gh issue create` or the GitHub API. They skip the form, so GitHub does not check its required fields or add its label. Give the user the text for each field and the link to the form.
- Do not write an issue that breaks a rule of the guide or the issue form. Tell the user which rules it breaks and what must change.

## Code Changes

Follow the [Development](docs/development-guide.md#development) section of the Development Guide when you change the code. In particular:

- Before your first build or commit, set up the project as in [Development Setup](docs/development-guide.md#development-setup).
- Before every push, pass the checks in [Code and Tests](docs/development-guide.md#code-and-tests) and [Pre-commit Hooks](docs/development-guide.md#pre-commit-hooks).
- Update the documents that [Documentation](docs/development-guide.md#documentation) names for your change.
- Write commits as in [Commit Messages](docs/development-guide.md#commit-messages).
