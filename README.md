# Password Generator

![C](https://img.shields.io/badge/-C-A8B9CC?style=flat-square&logo=c&logoColor=black)
![Linux](https://img.shields.io/badge/-Linux-FCC624?style=flat-square&logo=linux&logoColor=black)
![Security](https://img.shields.io/badge/-Cryptographically%20Secure-214A80?style=flat-square&logo=gnupg&logoColor=white)

A cryptographically secure 16-character password generator written in C, using the Linux `getrandom()` syscall as entropy source and Fisher-Yates shuffle for unbiased character distribution.

---

## Why this isn't just `rand()`

Most toy password generators use `rand()` — seeded with `time()`, predictable, and vulnerable to modulo bias. This implementation makes different choices at every step:

| Concern | Common approach | This project |
|---|---|---|
| Entropy source | `rand()` / `time()` seed | `getrandom()` syscall (kernel entropy pool) |
| Modulo bias | `r % n` directly | Rejection sampling with `(UINT32_MAX/n)*n` limit |
| Character distribution | Sequential fill | Fisher-Yates shuffle on the full password |
| Memory | Stack buffer | `calloc()` + explicit `free()` |

---

## How it works

**1. Guaranteed character class coverage**

The first 4 characters are drawn from each class independently before any shuffle:
```
[0] → lowercase    [a-z]
[1] → uppercase    [A-Z]
[2] → digit        [0-9]
[3] → special      !@#$%^&*()_+-=[]{}<>?
[4..15] → full charset (83 characters)
```
This guarantees NIST SP 800-63B character class requirements are always met — a password will never come out as all-lowercase.

**2. Rejection sampling — no modulo bias**

```c
uint32_t random_index(uint32_t n) {
    uint32_t r;
    uint32_t limit = (UINT32_MAX / n) * n;
    do {
        getrandom(&r, sizeof(r), 0);
    } while (r >= limit);
    return r % n;
}
```
Without this, `r % n` over-represents low values when `UINT32_MAX` isn't divisible by `n`. The rejection loop discards values in the tail zone, ensuring a perfectly uniform distribution.

**3. Fisher-Yates shuffle**

After placing the guaranteed characters, the full password is shuffled using Fisher-Yates — each position is swapped with a random earlier position, giving every permutation equal probability.

---

## Build & run

**Requirements:** Linux (uses `getrandom()`, available since kernel 3.17)

```bash
git clone https://github.com/YOURPSEUDO/password-generator
cd password-generator
gcc -o passgen passgen.c
./passgen
```

**Output:**
```
Votre mot de passe est en cours de création
Voici votre mot de passe, ne le communiquez à personne : X7$kqMn!2LpRvT#w
```

---

## Security properties

- **Entropy source:** Linux kernel entropy pool via `getrandom()` — same source used by OpenSSL and /dev/urandom
- **Password length:** 16 characters
- **Charset size:** 83 characters (26 + 26 + 10 + 21)
- **Theoretical entropy:** log₂(83¹⁶) ≈ **102 bits** — well above the 80-bit threshold for high-security use cases
- **Bias:** none — rejection sampling + Fisher-Yates ensure uniform distribution across all 83¹⁶ possible passwords

---

## What I learned

- How `getrandom()` works vs `/dev/urandom` vs `rand()` and why it matters for security-sensitive code
- The modulo bias problem and how rejection sampling solves it at the cost of a rare extra syscall
- Why Fisher-Yates produces truly uniform permutations while naive swap-based shuffles don't
- Manual memory management in C: `calloc` zero-initializes (safer than `malloc` for password buffers), explicit `free` to avoid leaks