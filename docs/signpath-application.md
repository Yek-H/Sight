# SignPath Foundation application

Use the [application form](https://signpath.org/apply) after reviewing the [terms](https://signpath.org/terms.html). This is a draft. The project has no production signing credentials or approval yet.

## Project details

| Field | Value |
| --- | --- |
| Project | Sight |
| Maintainer and repository owner | [Yek-H](https://github.com/Yek-H) |
| Homepage and source | https://github.com/Yek-H/Sight |
| Download | https://github.com/Yek-H/Sight/releases/tag/v0.1.2 |
| License | [MIT](../LICENSE) |
| Code signing policy and privacy | [SIGNING.md](../SIGNING.md) |
| Build | [Windows workflow](../.github/workflows/windows.yml) on GitHub-hosted Windows x64 |
| Artifact configuration | [artifact.xml](../signpath/artifact.xml) |
| Requested format | Authenticode for Sight.exe inside a GitHub Actions ZIP |

## Suggested project description

Sight is a portable, open-source Windows desktop utility that draws a centered, click-through square on the primary display. It uses a Win32 message loop and leaves keyboard input untouched. It does not access game processes, inject code, collect user information or communicate over the network. The GitHub Actions build compiles C source and the Windows version resource with MSVC, then checks the actual window and its pixels. We seek signing for our own Sight.exe to let users verify the origin and integrity of public releases.

## Before applying

- Confirm two-factor authentication on GitHub and SignPath for all contributors with project access. The maintainer must enter their own contact details and confirm account security.
- Check that the public release, source, documentation and build history are accessible. Provide real usage and maintenance history if requested. A new project may need more history.
- Review the project roles and policy. Do not claim a sponsorship before acceptance.

## After acceptance

1. Connect the approved SignPath project to this repository. Limit the trusted source to the reviewed workflow on main, require manual approval for every request and restrict permissions to the assigned roles. Protect main and review workflow changes.
2. Import [artifact.xml](../signpath/artifact.xml) in SignPath. The workflow submits the ZIP produced by upload-artifact containing only Sight.exe. The required version parameter matches the product and file version strings. Validate the configuration in the SignPath portal.
3. Set GitHub Actions variables SIGNPATH_ORGANIZATION_ID, SIGNPATH_PROJECT_SLUG, SIGNPATH_POLICY_SLUG and SIGNPATH_ARTIFACT_SLUG to the assigned values. Store the submitter token in the GitHub Actions secret SIGNPATH_API_TOKEN. Never commit a token or private key. Set SIGNPATH_ENABLED to true only when the integration is ready.
4. Once approved, add the required attribution to the [Code signing policy](../SIGNING.md) and keep the policy linked on every release. Use “Free code signing provided by [SignPath.io](https://signpath.io/), certificate by [SignPath Foundation](https://signpath.org/)”.
5. Bump all four version fields in src/Sight.rc together for a new version. Merge to main after review. Run Windows manually from main with the signed release box checked. Verify the commit and artifacts in SignPath before approving. The job waits for up to 30 minutes. A signed build must pass Windows signature validation before GitHub publishes it. Existing releases are never replaced.
6. Verify the published ZIP against its checksum and inspect the extracted file with `Get-AuthenticodeSignature .\Sight.exe`. The status must be Valid and the signer must match the approved project certificate.

[Integration reference](https://docs.signpath.io/trusted-build-systems/github) · [Artifact configuration examples](https://docs.signpath.io/artifact-configuration/examples)
