# stpsolver
A collection of Ada programs created to solve various [Simon Tatham's puzzle games](https://www.chiark.greenend.org.uk/~sgtatham/puzzles/). Written by hand, no AI tools for generating code, no cheating for coming up with algorithms.

## Setting Up in Visual Studio Code
* Install `gnat gprbuild` on your machine
* Install [Ada & Spark extension](https://marketplace.visualstudio.com/items?itemName=AdaCore.ada)
* Ada extension is likely to fail, so run
  ```sh
  gprconfig --batch --config=Ada -o default.cgpr
  ```
* Edit `.vscode/settings.json`:
  ```json
  {
    "ada.projectFile": "stpsolver.gpr",
    "ada.gprConfigurationFile": "default.cgpr"
  }
  ```
