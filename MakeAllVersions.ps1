param (
    [switch]$ReleaseSwitch
)

if ($ReleaseSwitch) {
    & make -j all HS2_FW_VERSION=0 RELEASE=1
    & make -j all HS2_FW_VERSION=1 RELEASE=1
    & make -j all HS2_FW_VERSION=2 RELEASE=1
    & make -j all HS2_FW_VERSION=3 RELEASE=1
    & make -j all HS2_FW_VERSION=4 RELEASE=1
    & make -j all HS2_FW_VERSION=5 RELEASE=1
    & make -j all HS2_FW_VERSION=6 RELEASE=1
    & make -j all HS2_FW_VERSION=7 RELEASE=1
    & make -j all HS2_FW_VERSION=8 RELEASE=1
    & make -j all HS2_FW_VERSION=9 RELEASE=1
    & make -j all HS2_FW_VERSION=10 RELEASE=1
    & make -j all HS2_FW_VERSION=11 RELEASE=1
}
else {
    & make -j all HS2_FW_VERSION=0
    & make -j all HS2_FW_VERSION=1 
    & make -j all HS2_FW_VERSION=2 
    & make -j all HS2_FW_VERSION=3 
    & make -j all HS2_FW_VERSION=4 
    & make -j all HS2_FW_VERSION=5 
    & make -j all HS2_FW_VERSION=6 
    & make -j all HS2_FW_VERSION=7 
    & make -j all HS2_FW_VERSION=8 
    & make -j all HS2_FW_VERSION=9 
    & make -j all HS2_FW_VERSION=10 
    & make -j all HS2_FW_VERSION=11 
}

