import re
import sys

def extract_relevant_samples(text):
    samples = {}

    blocks = text.strip().split("\n\nSample: ")
    for block in blocks:
        lines = block.split("\n")
        sample_name = lines[0].replace("Sample: \"", "").replace("\"", "")
        prefix = re.sub(r"__(1up|1down)$", "", sample_name)

        ntuple_files = []
        ntuple_name = None

        for line in lines:
            if line.startswith("  NtupleFiles"):
                ntuple_files = line.split(":")[1].split(",")
            elif line.startswith("  NtupleName"):
                ntuple_name = line.split(":")[1]  # Extract NtupleName

        selected_files = [f for f in ntuple_files if "Wt_inclusive_DR" in f or "Wt_inclusive_DR" in f]

        # Ensure ALL files belong to singletop_tchan or singletop_schan, exclude mixed ones
        if selected_files and all(("Wt_inclusive_DR" in f or "Wt_inclusive_DR" in f) for f in selected_files):
            if prefix not in samples:
                samples[prefix] = {}
            samples[prefix][sample_name] = {"files": selected_files, "ntuple_name": ntuple_name}

    return samples

def format_output(samples):
    output = []
    for prefix, variations in samples.items():
        #output.append(f"Prefix: {prefix}\n")
        for var_name, data in variations.items():
            ntuple_name = data["ntuple_name"]
            files = ", ".join(data["files"])
            output.append(f"Sample: \"{var_name}\"\n  NtupleName: {ntuple_name}\n  NtupleFiles: {files}\n  Type: BACKGROUND\n")
    return "\n".join(output)

def main():
    if len(sys.argv) < 2:
        print("Usage: python3 extractor.py <input_file>")
        sys.exit(1)

    input_filename = sys.argv[1]
    
    try:
        with open(input_filename, "r") as file:
            data = file.read()
        
        filtered_samples = extract_relevant_samples(data)
        print(format_output(filtered_samples))
    
    except FileNotFoundError:
        print(f"Error: File '{input_filename}' not found.")
        sys.exit(1)

if __name__ == "__main__":
    main()

