# Native file URI conversion

`oh_ability_file_uri.h` complements the generated file picker facade with API 12+
system URI conversion. `OHAbility_FileUri_FromPath` attaches the application's
file URI identity; `OHAbility_FileUri_ToPath` uses the SDK's bundle-aware path
rules. Do not obtain another application's file path by removing a URI authority.

The input length excludes the terminating NUL. Results are owned `malloc`
strings and must be freed by the caller. Errors preserve the native error code.
Conversion alone neither grants access nor guarantees the file exists. Picker
and pasteboard authorization still applies when the application opens a file.

The optional `files` target links `libohfileuri`; no ArkTS route or N-API value
is needed for these conversions.
