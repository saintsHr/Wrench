#!/usr/bin/env bash

set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "$SCRIPT_DIR")"

SHADER_DIR="$ROOT_DIR/shaders"

CPP_OUT="$1"
HPP_OUT="$2"

mkdir -p "$(dirname "$CPP_OUT")"
mkdir -p "$(dirname "$HPP_OUT")"

cat > "$HPP_OUT" <<EOF
// Auto-generated file. Do not edit.

#pragma once

namespace Wrench::Renderer::EmbeddedShaders {

EOF

cat > "$CPP_OUT" <<EOF
// Auto-generated file. Do not edit.

#include "_embedded_shaders.hpp"

namespace Wrench::Renderer::EmbeddedShaders {

EOF

while IFS= read -r -d '' shader; do
    relative_path="${shader#"$SHADER_DIR"/}"
    varname=$(echo "$relative_path" | sed 's/[^a-zA-Z0-9]/_/g')

    if [[ "$varname" =~ ^[0-9] ]]; then
        varname="_$varname"
    fi

    echo "extern const char* const $varname;" >> "$HPP_OUT"

    cat >> "$CPP_OUT" <<EOF
const char* const $varname = R"SHADER(

$(cat "$shader")

)SHADER";

EOF

done < <(find "$SHADER_DIR" -type f -name '*.glsl' -print0 | sort -z)

cat >> "$HPP_OUT" <<EOF

}
EOF

cat >> "$CPP_OUT" <<EOF

}
EOF
