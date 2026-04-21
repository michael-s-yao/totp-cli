# totp-cli

[![LICENSE](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE.md)
[![CONTACT](https://img.shields.io/badge/contact-hello%40michaelsyao.com-blue)](mailto:hello@michaelsyao.com)

`totp-cli` is a lightweight command-line TOTP (Time-based One-Time Password) authenticator that is run entirely locally. It allows you to generate 6-digit 2FA codes from the terminal without needing a phone.

## Requirements

- `g++` with C++11 support
- OpenSSL (`brew install openssl` on macOS, `apt install libssl-dev` on Ubuntu/Debian)

## Installation

To install our tool, first clone the `totp-cli` repository:

```sh
git clone https://github.com/michael-s-yao/totp-cli.git
cd totp-cli
```

You can then install our tool by running the following:

```sh
make
sudo make install
```

Note that we have only tested our tool on Linux and macOS machines. Windows machines are not supported at this time.

## Usage

```sh
totp <acct>                  Print the current TOTP code for an account
totp add <acct> <secret>     Add a new account
totp modify <acct> <secret>  Update the secret for an existing account
totp delete <acct>           Remove an account
totp list                    List all saved accounts
```

The `<secret>` is the Base32-encoded seed provided by the service when setting up 2FA (the same string you would normally scan as a QR code). As an example,

```sh
$ totp add github JBSWY3DPEHPK3PXP
$ totp github
Account    : github
Code       : 482910
Expires in : 14s
```

## Storage

Account secrets are stored in plaintext at `~/.totp/accounts.dat`. Ensure the file permissions on that directory are appropriately restricted.

## License

This repository is MIT licensed (see [LICENSE](LICENSE)).
