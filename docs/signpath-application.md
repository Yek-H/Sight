# Optional SignPath Foundation integration

This integration is inactive. For current releases use [GitHub attestations and Sigstore](../SIGNING.md).

Use the [application form](https://signpath.org/apply) after reviewing the [terms](https://signpath.org/terms.html). This page preserves the original application template. The project has no production signing credentials or approval yet.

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
3. Create a GitHub environment named `signing` and restrict deployments to the `main` branch. Store the SignPath submitter token as the environment secret `SIGNPATH_API_TOKEN`. Keep this token out of repository secrets and source control.
4. Set the Actions variables `SIGNPATH_ORGANIZATION_ID`, `SIGNPATH_PROJECT_SLUG`, `SIGNPATH_POLICY_SLUG` and `SIGNPATH_ARTIFACT_SLUG` to the values assigned to Sight. Check that the approved certificate's simple subject name is `SignPath Foundation`. The workflow rejects other publishers.
5. Add the required attribution to the [Code signing policy](../SIGNING.md) and keep it linked on every release. Use “Free code signing provided by [SignPath.io](https://signpath.io/), certificate by [SignPath Foundation](https://signpath.org/)”.
6. Set the **repository** variable `SIGNPATH_ENABLED` to `true` only when the integration is ready. The build checks this flag before it can enter the signing environment.

## Running the Windows workflow

Open [Actions → Windows](https://github.com/Yek-H/Sight/actions/workflows/windows.yml) and choose **Run workflow** on `main`. Select at most one checkbox.

| Selection | Result |
| --- | --- |
| `publish_attested` | Publish the Sigstore signatures, GitHub attestation and verified files without requesting SignPath. |
| None | Build, test and package an unsigned ZIP, as on pushes and pull requests. |
| `signed_build` | Request signing and produce a verified ZIP in Actions without creating a tag or release. |
| `signed_release` | Request signing and publish the verified ZIP and SHA256SUMS.txt for a new version. |

For approved SignPath integrations only, use `signed_build` first. Actions artifacts in this public repository may be downloaded by other users. For a new release, update all four version fields in [Sight.rc](../src/Sight.rc) and merge the reviewed change before running `signed_release`. Existing releases are never replaced.

The workflow follows [OptiScaler’s manual build](https://github.com/optiscaler/OptiScaler/blob/0a513e22e291b3bb808cbff1ee4ca260d7ee0fd2/.github/workflows/just_build.yml). It passes the unsigned artifact ID to SignPath and packages the returned binary. Sight uses its own project settings and pins the v3 action. Review the commit and artifact in SignPath before approving each request. The action waits up to 30 minutes. A failed or rejected request stops packaging and publication.

For SignPath builds, compare the ZIP's SHA-256 with the Actions summary or published checksum. After extraction, run `Get-AuthenticodeSignature .\Sight.exe` and check for status `Valid` and the expected publisher.

[Integration reference](https://docs.signpath.io/trusted-build-systems/github) · [Artifact configuration examples](https://docs.signpath.io/artifact-configuration/examples)
