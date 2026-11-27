clgain
======
a very very simple CLAP plugin just to learn the basics and setup the toolchain

installing
----------
run:
        make install
to uninstall:
        make uninstall

installs in `~/.clap' by default.

using with DAWs which don't support CLAP
----------------------------------------
use clap-wrapper[1] to make a small VST/AU plugin which directly wraps any CLAP
plugin.

[1]: https://github.com/free-audio/clap-wrapper
