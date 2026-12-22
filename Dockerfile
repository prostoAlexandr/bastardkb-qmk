# Build environment for the Dilemma firmware, used by build_dilemma.sh.
#
# This is the official QMK image (qmk CLI 1.2.0, arm-none-eabi-gcc 15.2.0),
# pinned by digest so that it can be recreated exactly as it is now.
# To update the toolchain, replace the digest with a newer one, or with ":latest".
#
# The sources are not copied in, build_dilemma.sh mounts the repository instead.
FROM ghcr.io/qmk/qmk_cli@sha256:b7d7fa8fb4432b569931de5ad59098cb788f440ed61a62c5126746b71aee0f4a

# The container runs as the calling user, who has no home directory inside.
ENV HOME=/tmp
