/*
============================================================================
Name : 15.c
Author : Poojan Pandya
Description : WWrite a program to display the environmental variable of the user (use environ).
Date: 7th Sept, 2025.
============================================================================
*/

#include <stdio.h>

extern char **environ;

int main() {
    char **env = environ;
    while (*environ != NULL) {
        printf("%s\n", *environ++);
    }
    
    return 0;
}

/*
➜  15 gcc 15.c
➜  15 ./a.out
Environmental Variables:
=======================

TERM_SESSION_ID=w0t0p0:84E93A34-A925-4488-AF4F-929A98A33E1A
SSH_AUTH_SOCK=/private/tmp/com.apple.launchd.p39NiGp7ZK/Listeners
LC_TERMINAL_VERSION=3.5.14
COLORFGBG=15;0
ITERM_PROFILE=Default
XPC_FLAGS=0x0
LANG=en_IN.UTF-8
PWD=/Users/poojanpandya/Documents/SS/15
SHELL=/bin/zsh
__CFBundleIdentifier=com.googlecode.iterm2
SECURITYSESSIONID=186ab
TERM_FEATURES=T3LrMSc7UUw9Ts3BFGsSyHNoSxF
TERM_PROGRAM_VERSION=3.5.14
TERM_PROGRAM=iTerm.app
PATH=/opt/homebrew/bin:/opt/homebrew/sbin:/usr/local/bin:/System/Cryptexes/App/usr/bin:/usr/bin:/bin:/usr/sbin:/sbin:/var/run/com.apple.security.cryptexd/codex.system/bootstrap/usr/local/bin:/var/run/com.apple.security.cryptexd/codex.system/bootstrap/usr/bin:/var/run/com.apple.security.cryptexd/codex.system/bootstrap/usr/appleinternal/bin:/Applications/iTerm.app/Contents/Resources/utilities
LC_TERMINAL=iTerm2
COLORTERM=truecolor
COMMAND_MODE=unix2003
TERM=xterm-256color
TERMINFO_DIRS=/Applications/iTerm.app/Contents/Resources/terminfo:/usr/share/terminfo
HOME=/Users/poojanpandya
TMPDIR=/var/folders/p0/kjc49ls10h797hgkzsmqbt0w0000gn/T/
USER=poojanpandya
XPC_SERVICE_NAME=0
LOGNAME=poojanpandya
LaunchInstanceID=38147086-651A-4F4C-AC5B-F9A6FBA4665C
__CF_USER_TEXT_ENCODING=0x0:0:0
ITERM_SESSION_ID=w0t0p0:84E93A34-A925-4488-AF4F-929A98A33E1A
SHLVL=1
OLDPWD=/Users/poojanpandya/Documents/SS
HOMEBREW_PREFIX=/opt/homebrew
HOMEBREW_CELLAR=/opt/homebrew/Cellar
HOMEBREW_REPOSITORY=/opt/homebrew
INFOPATH=/opt/homebrew/share/info:
ZSH=/Users/poojanpandya/.oh-my-zsh
PAGER=less
LESS=-R
LSCOLORS=Gxfxcxdxbxegedabagacad
LS_COLORS=di=1;36:ln=35:so=32:pi=33:ex=31:bd=34;46:cd=34;43:su=30;41:sg=30;46:tw=30;42:ow=30;43
_=/Users/poojanpandya/Documents/SS/15/./a.out
*/