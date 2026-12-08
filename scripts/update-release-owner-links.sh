#!/usr/bin/env bash
# Preview historical release notes affected by the repository transfer.
# Pass --apply to update their bodies using the authenticated GitHub CLI.
set -euo pipefail

case "${1-}" in
    ''|--apply) ;;
    *) echo "Usage: $0 [--apply]" >&2; exit 2 ;;
esac

releases=repos/Bitfaring/Deskhub/releases
rewrite='
    def update_links:
        split("https://github.com/manhpham90vn/Deskhub/blob/main/PRIVACY.md")
        | join("https://bitfaring.com/products/deskhub/privacy/")
        | split("https://github.com/manhpham90vn/Deskhub/")
        | join("https://github.com/Bitfaring/Deskhub/")
        | split("https://raw.githubusercontent.com/manhpham90vn/Deskhub/")
        | join("https://raw.githubusercontent.com/Bitfaring/Deskhub/");
'

gh api --paginate "$releases" |
    jq -r "$rewrite"' .[] | select(.body != null and (.body | update_links) != .body)
        | [.id, .tag_name] | @tsv' |
    while IFS=$'\t' read -r id tag; do
        echo "$tag"
        if [[ ${1-} == --apply ]]; then
            gh api "$releases/$id" |
                jq "$rewrite"' {body: (.body | update_links)}' |
                gh api --method PATCH "$releases/$id" --input - --silent
        fi
    done
