# CONTRIBUTING

> [!NOTE]
> Most of the guidelines below are directly taken from [Angular's Commit Message Format](https://github.com/angular/angular/blob/main/contributing-docs/commit-message-guidelines.md), which has been modified to match the needs of our project.

## Commit Message Format

We have very precise rules over how our Git commit messages must be formatted. This format leads to easier to read commit history and makes it analyzable for changelog generation.

Each commit message consists of a **header**, a **body**, and a **footer**:


```
<header>
<BLANK LINE>
<body>
<BLANK LINE>
<footer>
```

- The `header` is mandatory and must conform to the [Commit Message Header](#commit-header) format.
- The `body` is mandatory for all commits except for those of type "docs".
- When the body is present, it must be at least 20 characters long and must conform to the [Commit Message Body](#commit-body) format.
- The `footer` is optional. The [Commit Message Footer](#commit-footer) format describes what the footer is used for and the structure it must have.


## <a name="commit-header"></a>Commit Message Header

```
<type>(<scope>): <short summary>
  │       │             │
  │       │             └─⫸ Summary in present tense. Not capitalized. No period at the end.
  │       │
  │       └─⫸ Commit Scope: animations|bazel|benchpress|common|compiler|compiler-cli|core|
  │                          elements|forms|http|language-service|localize|platform-browser|
  │                          platform-browser-dynamic|platform-server|router|service-worker|
  │                          upgrade|zone.js|packaging|changelog|docs-infra|migrations|
  │                          devtools
  │
  └─⫸ Commit Type: build|ci|docs|feat|fix|perf|refactor|test
```

The `<type>` and `<summary>` fields are mandatory, the `(<scope>)` field is optional.


### Type

Must be one of the following:

| Type         | Description                                                                                         |
|--------------|-----------------------------------------------------------------------------------------------------|
| **build**    | Changes that affect the build system or external dependencies (example scopes: gulp, broccoli, npm) |
| **ci**       | Changes to our CI configuration files and scripts (examples: Github Actions, SauceLabs)             |
| **docs**     | Documentation only changes                                                                          |
| **feat**     | A new feature                                                                                       |
| **fix**      | A bug fix                                                                                           |
| **perf**     | A code change that improves performance                                                             |
| **refactor** | A code change that neither fixes a bug nor adds a feature                                           |
| **test**     | Adding missing tests or correcting existing tests                                                   |

### <a name="scope"></a> Scope

Must be one of the following:

| Scope          | Description
| -------        | ----------- 
| **guidelines** | Changes to our guidelines
| **infra**    | Changes to our recommended infrastructure
| **security** | Security hardening measures
| **scripts**  | Changes or additions to scripts
