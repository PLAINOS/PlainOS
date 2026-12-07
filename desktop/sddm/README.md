# PlainOS SDDM theme

The `plainos` theme provides a rounded dark login card, a username/password
form, a session selector, and clear authentication feedback. It delegates
authentication to SDDM; it does not store passwords or change account policy.

It is installed only in the desktop ISO profile. The SDDM theme is activated
through `/etc/sddm.conf.d/10-plainos-theme.conf`.

Validation still required: run the greeter in a Debian 13 Plasma 6 VM and test
keyboard navigation, high-DPI scaling, multiple sessions, login failure, and
login success before promoting the ISO to a release.
