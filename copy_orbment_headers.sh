#!/bin/bash
DST_DIR="orbment_for_linuxrt_headers"
SRC_DIR="orbment_for_linuxrt"

if [ -d "$DST_DIR" ]; then
	rm -rf "$DST_DIR"/*
else
	mkdir -p "$DST_DIR"
fi

cd "$SRC_DIR" && find . -type f \( -name "*.h" -o -name "*.hpp" \) -exec cp --parents {} "../$DST_DIR/" \; && cd -
