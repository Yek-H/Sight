# Code signing policy

Sight v0.1.2 is unsigned. The project is preparing to apply to the SignPath Foundation.
No sponsorship or certificate has been granted. We will identify signed releases in their release notes.

## Roles

[The maintainer, Yek-H](https://github.com/Yek-H), is the committer, reviewer of external contributions and signing approver.
External changes require review before merging. The approver reviews the commit, build steps, workflow, dependency revisions and artifact before manually approving each signing request. A successful build alone does not authorize a signature.

## Scope

Only Sight.exe built by GitHub Actions from this repository's reviewed main branch is eligible.
The signing configuration restricts the product, company, original filename and version.
The signing job checks the Authenticode signature, the SignPath Foundation publisher name and the release metadata. Packaging checks the executable against its verified SHA-256 digest. Only an explicit signed release request can publish a new version.
We do not accept uploaded binaries for signing. A failed signing request blocks the signed release.

## Privacy

Sight sends no information to other networked systems. It does not collect usage data, account details or keystroke logs.
GitHub hosts downloads under its own [privacy statement](https://docs.github.com/en/site-policy/privacy-policies/github-general-privacy-statement).

[Application draft and activation steps](docs/signpath-application.md)
