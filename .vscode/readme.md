# debug build
make debug

# release build
make release

# run tests !!! make build first
make test

# compile_files
make compile_files

# generate_parser
make generate_parser

# run compiler !!! *.rs is the input file
./bin/compiler inputFiles/testfiles/*.rs
