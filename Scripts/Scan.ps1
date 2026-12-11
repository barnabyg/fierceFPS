# No third-party package manifests. Check tracked text for leaked common credentials.
git grep -IlE '(SecurityToken=[[:alnum:]]{16}|BEGIN (RSA |EC |OPENSSH )?PRIVATE KEY|gh[pousr]_[[:alnum:]]{36}|AKIA[A-Z0-9]{16})'
if ($LASTEXITCODE -ne 1) { throw 'Credential scan failed or found a match' }
