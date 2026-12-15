# Security Policy

Nyaa Paper runs wallpapers you've subscribed to on the Steam Workshop by starting `linux-wallpaperengine` as a child process. Steam does the downloading, Nyaa Paper only reads what's already on disk, but the wallpapers themselves are third-party content, so it's worth understanding what that means before you trust it blindly.

## Supported versions

| Version | Supported |
|---------|-----------|
| 0.3.x   | ✅ |
| < 0.3 (the Java app) | ❌ |

## Reporting a vulnerability

If you find a vulnerability in Nyaa Paper itself, not in `linux-wallpaperengine` and not in a specific wallpaper, report it privately:

- **GitHub:** [Report a vulnerability](https://github.com/diode701/nyaapaper/security/advisories/new) (private, only you and I see it)
- **Email:** undeadsan7@gmail.com
- **Do not** open a public GitHub issue.

I'll get back to you as soon as I can, and once it's fixed a security advisory goes up with the release.

## Scope

**In scope:**
- The daemon (`nyaa-paperd`) and its D-Bus interface (`org.nyaa.Paper`)
- The Qt client
- The Flatpak packaging and its permissions: read-only access to Steam's workshop and Wallpaper Engine folders, `~/Pictures` for screenshots, and `~/.config/nyaa-paper`

**Out of scope:**
- Vulnerabilities in `linux-wallpaperengine`, report them [upstream](https://github.com/Almamu/linux-wallpaperengine)
- Malicious workshop content, since wallpapers can carry scripts and shaders and you run them at your own risk
