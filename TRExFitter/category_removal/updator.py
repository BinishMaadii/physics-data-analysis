import re

# Read the config file
config_path = "blind_complete_tty_except_wty_PS_Cat_subCat_updated.config"  # Replace with the actual path to your config file
with open(config_path, "r") as file:
    lines = file.readlines()

# Process each line
updated_lines = []
for line in lines:
    if re.search(r'(UnfoldingSystematic|Systematic|Title|NuisanceParameter):\s*"CategoryReduction_', line):
        line = re.sub(r'("CategoryReduction_)', '"', line)  # Remove only the prefix
    elif re.search(r'(UnfoldingSystematic|Systematic|Title|NuisanceParameter):\s*"weight_bTagSF_DL1r_77_', line):
        line = re.sub(r'("weight_bTagSF_DL1r_77_|bTagSF_DL1r_77_)','bTagSF_', line)
    elif re.search(r'(UnfoldingSystematic|Systematic|Title|NuisanceParameter):\s*"leptonSF_', line):
        line = re.sub(r'("leptonSF_)','"', line)
    elif re.search(r'(UnfoldingSystematic|Systematic|Title|NuisanceParameter):\s*"JET_EffectiveNP_', line):
        line = re.sub(r'(JET_EffectiveNP_)','JET_', line)
    updated_lines.append(line)

# Write back the modified content
with open(config_path, "w") as file:
    file.writelines(updated_lines)

print("Config file updated successfully!")

