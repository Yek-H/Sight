# Code signing policy

Starting with v0.1.3, Sight publishes GitHub Artifact Attestations and detached Sigstore Cosign signatures for the Windows x64 ZIP and the standalone `Sight.exe`. The executable is identical to the one inside the ZIP. The earlier v0.1.0 and v0.1.2 releases lack these proofs.

Sight v0.1.3 has no embedded Windows Authenticode signature. Windows can still display an unknown publisher warning. The verification steps below check the files and their origin. They do not establish game compatibility or audit the source code.

## Verify with GitHub CLI

Download the files from [Sight releases](https://github.com/Yek-H/Sight/releases). In the download folder, use an up-to-date [GitHub CLI](https://cli.github.com/) with `gh auth login`. These PowerShell commands verify the repository, workflow, branch and hosted runner. Use the full commit ID from the intended release with `--source-digest` to pin a specific build and avoid accepting an older version.

```powershell
$workflow = 'Yek-H/Sight/.github/workflows/windows.yml'
gh attestation verify .\Sight-v0.1.3-win-x64.zip -R Yek-H/Sight --signer-workflow $workflow --source-ref refs/heads/main --deny-self-hosted-runners
gh attestation verify .\Sight.exe -R Yek-H/Sight --signer-workflow $workflow --source-ref refs/heads/main --deny-self-hosted-runners
```

The release includes the GitHub attestation for both files in `provenance.jsonl`. To use this copy, append `--bundle .\provenance.jsonl` to either command.

## Verify with Sigstore Cosign

Download the matching `.sigstore.json` file next to each file you want to verify. With [Cosign 3](https://docs.sigstore.dev/cosign/system_config/installation/) in PowerShell, run the command for your file. This check needs no GitHub login.

```powershell
$identity = 'https://github.com/Yek-H/Sight/.github/workflows/windows.yml@refs/heads/main'
$issuer = 'https://token.actions.githubusercontent.com'
cosign verify-blob --bundle .\Sight-v0.1.3-win-x64.zip.sigstore.json --certificate-identity $identity --certificate-oidc-issuer $issuer .\Sight-v0.1.3-win-x64.zip
cosign verify-blob --bundle .\Sight.exe.sigstore.json --certificate-identity $identity --certificate-oidc-issuer $issuer .\Sight.exe
```

Stop if verification fails. `SHA256SUMS.txt` also provides checksums for the five other assets. A checksum alone cannot establish who published a file.

## Release process

[Yek-H](https://github.com/Yek-H) maintains the repository and reviews release changes. Update all four version fields in `src/Sight.rc` together. From [Actions → Windows](https://github.com/Yek-H/Sight/actions/workflows/windows.yml), run the workflow on `main` with **publish_attested** selected. Push and pull request builds only run tests and package the executable.

GitHub-hosted runners compile the project from source, test the marker and check the PE metadata. The signing job checks both file digests, signs with short-lived credentials from GitHub Actions OIDC and records SLSA build provenance. It verifies the signatures, workflow identity and source commit. Only the separate publishing job can write releases. It checks the published attestations and downloads the release again to compare all six assets. Existing tags are preserved.

The optional [SignPath integration](docs/signpath-application.md) is disabled. A requested Authenticode build must pass its own checks before any release can proceed.

## Privacy

Sight sends no information to other networked systems. It does not collect usage data, account details or keystroke logs. GitHub hosts downloads under its own [privacy statement](https://docs.github.com/en/site-policy/privacy-policies/github-general-privacy-statement).
