const vscode = require("vscode");
const path = require("path");

const KEYWORDS = [
  ["create", "Starts a declaration for a function, class, or object.\n\nExamples:\n- `create a function called Name`\n- `create a class called Name`\n- `create an object from Name called instance`"],
  ["a", "Article used in declarations, such as `create a function` or `create a class`."],
  ["an", "Article used in declarations, particularly `create an object`."],
  ["function", "Declares a user-defined function.\n\nSyntax:\n`create a function called Name`\n`receive parameter1, parameter2`\n`...`\n`end`"],
  ["called", "Introduces the name of a function, class, or object in a declaration."],
  ["receive", "Declares the parameters received by a function, action, or constructor.\n\nExample: `receive first, second`"],
  ["with", "Introduces arguments passed to a function, action, or typed input declaration.\n\nExamples:\n- `call add with 2, 3`\n- `tell calculator to Add with 2, 3`\n- `ask \"Age?\" with int`"],
  ["call", "Invokes a user-defined or built-in function.\n\nSyntax: `call functionName with arguments`\n\nExample: `call sqrt with 25`"],
  ["return", "Ends the current function invocation and returns zero, one, or multiple values.\n\nExamples:\n- `return`\n- `return result`\n- `return first, second`"],
  ["remember", "Declares one or more variables.\n\nSyntax: `remember name as expression`\n\nExample: `remember total as 10`"],
  ["as", "Separates variable names from their initial expression in a `remember` declaration.\n\nExample: `remember total as 10`"],
  ["show", "Evaluates and displays an expression.\n\nExample: `show 10 + 5`"],
  ["if", "Begins a conditional statement.\n\nSyntax: `if condition then`"],
  ["is", "Introduces a comparison condition.\n\nExample: `if value is greater than 10 then`"],
  ["greater", "Used with `than` to express a greater-than comparison.\n\nExample: `value is greater than 10`"],
  ["less", "Used with `than` to express a less-than comparison.\n\nExample: `value is less than 10`"],
  ["than", "Completes the `greater than` and `less than` comparison phrases."],
  ["then", "Separates an `if` condition from its conditional body."],
  ["otherwise", "Introduces the alternative branch of a conditional.\n\nExample: `otherwise`"],
  ["end", "Closes a language block, including functions, classes, actions, conditionals, and loops."],
  ["repeat", "Starts a counted repetition loop.\n\nExample: `repeat 5 times`"],
  ["while", "Starts a loop that continues while its condition is true.\n\nSyntax: `while condition do`"],
  ["do", "Introduces the body of a loop, such as a `while` loop."],
  ["times", "Specifies the repetition count in a `repeat` loop.\n\nExample: `repeat 5 times`"],
  ["break", "Immediately exits the innermost active loop. Using it outside a loop causes a runtime error."],
  ["continue", "Skips the remaining statements in the current loop iteration and proceeds to the next iteration. Using it outside a loop causes a runtime error."],
  ["class", "Declares a class containing a constructor and actions.\n\nSyntax: `create a class called Name`"],
  ["constructor", "Declares the constructor of a class. It runs automatically when an object of that class is created.\n\nExample:\n`constructor`\n`receive name`\n`set self's name as name`\n`end`"],
  ["action", "Declares an operation belonging to a class.\n\nSyntax: `action ActionName`\n\nActions normally receive an implicit `self` receiver."],
  ["object", "Used to create an instance of a class.\n\nSyntax: `create an object from ClassName with arguments called objectName`"],
  ["from", "Specifies the source module in an import or the class used to create an object.\n\nExamples:\n- `from Helpers import add`\n- `create an object from Calculator called calc`"],
  ["set", "Assigns a value to an object property.\n\nExample: `set self's name as name`"],
  ["to", "Introduces the target action in a `tell` statement and appears in comparison syntax.\n\nExample: `tell calculator to Add`"],
  ["tell", "Invokes an action on an object.\n\nSyntax: `tell objectName to ActionName with arguments`"],
  ["true", "Boolean literal representing true."],
  ["false", "Boolean literal representing false."],
  ["and", "Logical AND operator. Both conditions must be true."],
  ["or", "Logical OR operator. At least one condition must be true."],
  ["not", "Logical NOT operator. Negates a boolean condition."],
  ["import", "Introduces names to import from a module.\n\nExample: `from Helpers import add`"],
  ["export", "Marks a function, variable, or class declaration as available for importing from its module."],
  ["ask", "Reads user input and evaluates to a value.\n\nSyntax: `ask \"Prompt\" [with type] [default expression]`\n\nSupported types: `str`, `string`, `int`, `integer`, `long`, `char`, `float`, `double`, `bool`, `boolean`.\n\nWithout a type, input defaults to `str`. Empty input evaluates the default expression if supplied; otherwise it causes a runtime error. `char` requires exactly one character."],
  ["joined", "Reserved lexer token. There is currently no parser or runtime implementation for `joined`; do not use it as a supported language feature."],
  ["@noself", "Annotation for a class action that disables the implicit `self` receiver.\n\nExample:\n`@noself`\n`action Add`\n`receive first, second`\n`show first + second`\n`end`"]
];

const BUILTINS = [
  ["sqrt", "sqrt(number)", "Returns the square root of a number. Requires exactly 1 numeric argument."],
  ["pow", "pow(base, exponent)", "Raises base to exponent. Requires exactly 2 numeric arguments."],
  ["abs", "abs(number)", "Returns the absolute value. Requires exactly 1 numeric argument."],
  ["round", "round(number)", "Rounds a number to the nearest integer. Requires exactly 1 numeric argument."],
  ["floor", "floor(number)", "Returns the greatest integer less than or equal to the number. Requires exactly 1 numeric argument."],
  ["ceil", "ceil(number)", "Returns the smallest integer greater than or equal to the number. Requires exactly 1 numeric argument."],
  ["min", "min(number1, number2)", "Returns the smaller of two numbers. Requires exactly 2 numeric arguments."],
  ["max", "max(number1, number2)", "Returns the larger of two numbers. Requires exactly 2 numeric arguments."],
  ["log10", "log10(number)", "Returns the base-10 logarithm. Requires exactly 1 numeric argument."],
  ["ln", "ln(number)", "Returns the natural logarithm. Requires exactly 1 numeric argument."],
  ["exp", "exp(number)", "Returns e raised to the given power. Requires exactly 1 numeric argument."],
  ["sin", "sin(angle)", "Returns the sine of an angle in radians. Requires exactly 1 numeric argument."],
  ["cos", "cos(angle)", "Returns the cosine of an angle in radians. Requires exactly 1 numeric argument."],
  ["tan", "tan(angle)", "Returns the tangent of an angle in radians. Requires exactly 1 numeric argument."],
  ["asin", "asin(number)", "Returns the inverse sine. Requires exactly 1 numeric argument."],
  ["acos", "acos(number)", "Returns the inverse cosine. Requires exactly 1 numeric argument."],
  ["atan", "atan(number)", "Returns the inverse tangent in radians. Requires exactly 1 numeric argument."],
  ["degrees", "degrees(radians)", "Converts an angle from radians to degrees. Requires exactly 1 numeric argument."],
  ["radians", "radians(degrees)", "Converts an angle from degrees to radians. Requires exactly 1 numeric argument."],
  ["sign", "sign(number)", "Returns -1 for a negative number, 0 for zero, or 1 for a positive number. Requires exactly 1 numeric argument."],
  ["is_even", "is_even(number)", "Tests whether an integer is even. Requires exactly 1 numeric argument."],
  ["is_odd", "is_odd(number)", "Tests whether an integer is odd. Requires exactly 1 numeric argument."],
  ["gcd", "gcd(number1, number2)", "Returns the greatest common divisor of two integers. Requires exactly 2 numeric arguments."],
  ["lcm", "lcm(number1, number2)", "Returns the least common multiple of two integers. Requires exactly 2 numeric arguments."],
  ["is_prime", "is_prime(number)", "Tests whether an integer is prime. Requires exactly 1 numeric argument."],
  ["factorial", "factorial(number)", "Calculates the factorial of an integer. Requires exactly 1 numeric argument; the implementation supports values from 0 through 18."],
  ["is_perfect", "is_perfect(number)", "Tests whether an integer equals the sum of its positive proper divisors. Requires exactly 1 numeric argument."],
  ["sum_of_digits", "sum_of_digits(number)", "Returns the sum of the digits of an integer. Requires exactly 1 numeric argument."],
  ["reverse_number", "reverse_number(number)", "Reverses the decimal digits of an integer. Requires exactly 1 numeric argument."],
  ["is_palindrome", "is_palindrome(number)", "Tests whether an integer reads the same forwards and backwards. Requires exactly 1 numeric argument."],
  ["count_digits", "count_digits(number)", "Counts the decimal digits of an integer. Requires exactly 1 numeric argument."],
  ["is_armstrong", "is_armstrong(number)", "Tests whether an integer is an Armstrong number. Requires exactly 1 numeric argument."],
  ["fibonacci", "fibonacci(number)", "Calculates a Fibonacci sequence value for the supplied index. Requires exactly 1 numeric argument."],
  ["gcd_list", "gcd_list(number1, number2, ...)", "Returns the greatest common divisor across multiple integers. Requires at least 2 numeric arguments."],
  ["lcm_list", "lcm_list(number1, number2, ...)", "Returns the least common multiple across multiple integers. Requires at least 2 numeric arguments."],
  ["is_power_of_two", "is_power_of_two(number)", "Tests whether an integer is a power of two. Requires exactly 1 numeric argument."],
  ["is_power_of_three", "is_power_of_three(number)", "Tests whether an integer is a power of three. Requires exactly 1 numeric argument."],
  ["is_power_of_five", "is_power_of_five(number)", "Tests whether an integer is a power of five. Requires exactly 1 numeric argument."],
  ["is_power_of", "is_power_of(number, base)", "Tests whether the first number is a power of the specified base. Requires exactly 2 numeric arguments."],
  ["is_perfect_square", "is_perfect_square(number)", "Tests whether an integer is a perfect square. Requires exactly 1 numeric argument."],
  ["is_perfect_cube", "is_perfect_cube(number)", "Tests whether an integer is a perfect cube. Requires exactly 1 numeric argument."],
  ["is_power_of_ten", "is_power_of_ten(number)", "Tests whether an integer is a power of ten. Requires exactly 1 numeric argument."],
  ["is_power_of_six", "is_power_of_six(number)", "Tests whether an integer is a power of six. Requires exactly 1 numeric argument."],
  ["is_power_of_seven", "is_power_of_seven(number)", "Tests whether an integer is a power of seven. Requires exactly 1 numeric argument."],
  ["is_power_of_eight", "is_power_of_eight(number)", "Tests whether an integer is a power of eight. Requires exactly 1 numeric argument."],
  ["is_power_of_nine", "is_power_of_nine(number)", "Tests whether an integer is a power of nine. Requires exactly 1 numeric argument."],
  ["is_power_of_base", "is_power_of_base(number, base)", "Tests whether the first number is a power of the specified base. Requires exactly 2 numeric arguments."],
  ["isqrt", "isqrt(number)", "Returns the integer square root of an integer. Requires exactly 1 numeric argument."],
  ["icbrt", "icbrt(number)", "Returns the integer cube root of an integer. Requires exactly 1 numeric argument."],
  ["is_triangular", "is_triangular(number)", "Tests whether an integer is a triangular number. Requires exactly 1 numeric argument."],
  ["is_fibonacci", "is_fibonacci(number)", "Tests whether an integer belongs to the Fibonacci sequence. Requires exactly 1 numeric argument."]
];
function doc(text, example) {
  return new vscode.MarkdownString("**" + text + "**\n\n" + example);
}

function add(items, name, kind, detail, documentation, sortText) {
  const item = new vscode.CompletionItem(name, kind);
  item.detail = detail;
  item.documentation = documentation;
  item.sortText = sortText || name.toLowerCase();
  items.push(item);
}

function scan(document, position) {
  const lines = document.getText().split(/\r?\n/);
  const variables = new Map();
  const functions = new Map();
  const classes = new Map();
  const constructors = new Map();
  const propertyObjects = new Map();
  const objects = new Map();
  const scopes = [];
  const properties = new Map();
  const stack = [];

  const currentCallable = () => {
    for (let i = stack.length - 1; i >= 0; i--) {
      if (["function", "action", "constructor"].includes(stack[i].type)) {
        return stack[i].scope;
      }
    }
    return null;
  };

  const currentClass = () => {
    for (let i = stack.length - 1; i >= 0; i--) {
      if (stack[i].type === "class") return stack[i].info;
    }
    return null;
  };

  const readParams = (from) => {
    for (let j = from + 1; j < Math.min(lines.length, from + 5); j++) {
      const match = lines[j].match(/^\s*receive\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*$/);
      if (match) return match[1].split(",").map(x => x.trim());
      if (lines[j].trim()) break;
    }
    return [];
  };

  for (let i = 0; i < lines.length; i++) {
    const line = lines[i];
    const trimmed = line.trim();

    if (!trimmed || trimmed.startsWith("#")) continue;

    if (/^end\s*$/.test(trimmed)) {
      const closed = stack.pop();

      if (closed?.type === "block") {
        continue;
      }

      if (closed?.scope) closed.scope.endLine = i;
      if (closed?.info) closed.info.endLine = i;
      continue;
    }

    let match = line.match(/^\s*(?:export\s+)?create\s+(?:a|an)\s+class\s+called\s+([A-Za-z_]\w*)/);
    if (match) {
      const info = { name: match[1], actions: [], line: i, endLine: lines.length - 1 };
      classes.set(match[1], info.actions);
      constructors.set(match[1], []);
      propertyObjects.set(match[1], new Map());
      properties.set(match[1], new Set());
      stack.push({ type: "class", info });
      continue;
    }

    match = line.match(/^\s*(?:export\s+)?create\s+(?:a|an)\s+function\s+called\s+([A-Za-z_]\w*)/);
    if (match) {
      const scope = {
        type: "function",
        name: match[1],
        params: readParams(i),
        variables: new Map(),
        objects: new Map(),
        startLine: i,
        endLine: lines.length - 1
      };
      scope.params.forEach(name => scope.variables.set(name, "Parameter"));
      functions.set(match[1], scope.params);
      scopes.push(scope);
      stack.push({ type: "function", scope });
      continue;
    }

    match = line.match(/^\s*action\s+([A-Za-z_]\w*)/);
    if (match) {
      const owner = currentClass();
      const scope = {
        type: "action",
        name: match[1],
        className: owner ? owner.name : null,
        params: readParams(i),
        variables: new Map(),
        objects: new Map(),
        startLine: i,
        endLine: lines.length - 1
      };
      scope.params.forEach(name => scope.variables.set(name, "Parameter"));
      if (owner) {
        owner.actions.push({
          name: match[1],
          params: scope.params,
          properties: properties.get(owner.name)
        });
      }
      scopes.push(scope);
      stack.push({ type: "action", scope });
      continue;
    }

    if (/^\s*constructor\s*$/.test(line)) {
      const owner = currentClass();
      const scope = {
        type: "constructor",
        name: "constructor",
        className: owner ? owner.name : null,
        params: readParams(i),
        variables: new Map(),
        objects: new Map(),
        startLine: i,
        endLine: lines.length - 1
      };
      scope.params.forEach(name => scope.variables.set(name, "Parameter"));
      if (owner) constructors.set(owner.name, scope.params);
      scopes.push(scope);
      stack.push({ type: "constructor", scope });
      continue;
    }

    match = line.match(/^\s*receive\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*$/);
    if (match) {
      const callable = currentCallable();
      if (callable) {
        match[1].split(",").map(x => x.trim()).forEach(name => {
          if (!callable.params.includes(name)) callable.params.push(name);
          callable.variables.set(name, "Parameter");
        });
      } else {
        match[1].split(",").map(x => x.trim()).forEach(name => {
          variables.set(name, "Global parameter");
        });
      }
      continue;
    }

    match = line.match(/^\s*remember\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s+as\b/);
    if (match) {
      const callable = currentCallable();
      match[1].split(",").map(x => x.trim()).forEach(name => {
        if (callable) callable.variables.set(name, "Local variable");
        else variables.set(name, "Global variable");
      });
    }

    match = line.match(/self's\s+([A-Za-z_]\w*)\s+as\s+([A-Za-z_]\w*)/);
    if (match) {
      const owner = currentClass();
      if (owner && properties.has(owner.name)) {
        properties.get(owner.name).add(match[1]);
        const callable = currentCallable();
        const propertyClass = callable && callable.objects.get(match[2]);
        if (propertyClass) {
          propertyObjects.get(owner.name).set(match[1], propertyClass);
        }
      }
    }

    match = line.match(/^\s*create\s+(?:a|an)\s+object\s+from\s+([A-Za-z_]\w*)(?:\s+with\b.*?)?\s+called\s+([A-Za-z_]\w*)/);
    if (match) {
      const callable = currentCallable();
      if (callable) {
        callable.objects.set(match[2], match[1]);
        callable.variables.set(match[2], "Object instance of " + match[1]);
      } else {
        objects.set(match[2], match[1]);
        variables.set(match[2], "Object instance of " + match[1]);
      }
    }

    if (/^\s*(?:if\b|while\b|repeat\b)/.test(line)) {
      stack.push({ type: "block" });
    }
  }

  const lineNumber = position ? position.line : lines.length - 1;
  const activeScopes = scopes
    .filter(scope => scope.startLine <= lineNumber && lineNumber <= scope.endLine)
    .sort((a, b) => b.startLine - a.startLine);

  return {
    variables,
    functions,
    classes,
    constructors,
    propertyObjects,
    objects,
    scopes,
    activeScope: activeScopes[0] || null,
    properties
  };
}


function moduleParameters(lines, start) {
  for (let i = start + 1; i < Math.min(lines.length, start + 6); i++) {
    const match = lines[i].match(/^\s*receive\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*$/);
    if (match) return match[1].split(",").map(value => value.trim());
    if (lines[i].trim()) break;
  }
  return [];
}

function indexModuleExports(source) {
  const lines = source.split(/\r?\n/);
  const functions = new Map();
  const classes = new Map();
  const variables = new Map();

  for (let i = 0; i < lines.length; i++) {
    let match = lines[i].match(/^\s*export\s+remember\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s+as\b/);
    if (match) {
      for (const name of match[1].split(",").map(value => value.trim())) {
        variables.set(name, "Exported variable");
      }
      continue;
    }

    match = lines[i].match(/^\s*export\s+create\s+(?:a|an)\s+function\s+called\s+([A-Za-z_]\w*)/);
    if (match) {
      functions.set(match[1], moduleParameters(lines, i));
      continue;
    }

    match = lines[i].match(/^\s*export\s+create\s+(?:a|an)\s+class\s+called\s+([A-Za-z_]\w*)/);
    if (!match) continue;

    const info = { name: match[1], actions: [], constructorParams: [] };
    const stack = ["class"];

    for (let j = i + 1; j < lines.length && stack.length; j++) {
      const line = lines[j];
      const trimmed = line.trim();

      if (!trimmed || trimmed.startsWith("#")) continue;

      const action = line.match(/^\s*action\s+([A-Za-z_]\w*)/);
      if (action) {
        info.actions.push({
          name: action[1],
          params: moduleParameters(lines, j)
        });
        stack.push("action");
        continue;
      }

      if (/^\s*constructor\s*$/.test(line)) {
        info.constructorParams = moduleParameters(lines, j);
        stack.push("constructor");
        continue;
      }

      if (/^\s*(?:if\b|while\b|repeat\b)/.test(line)) {
        stack.push("block");
        continue;
      }

      if (/^end\s*$/.test(trimmed)) {
        stack.pop();
      }
    }

    classes.set(info.name, info);
  }

  return { functions, classes, variables };
}

async function getImportedSymbols(document) {
  const functions = new Map();
  const classes = new Map();
  const variables = new Map();
  const invalidImports = [];
  const moduleCache = new Map();
  const lines = document.getText().split(/\r?\n/);
  const folders = vscode.workspace.workspaceFolders || [];

  async function loadModule(moduleName) {
    if (moduleCache.has(moduleName)) return moduleCache.get(moduleName);

    const relative = moduleName.replace(/\./g, path.sep) + ".mslc";
    const candidates = [
      path.resolve(path.dirname(document.uri.fsPath), relative),
      ...folders.map(folder => path.resolve(folder.uri.fsPath, relative)),
      ...folders.map(folder => path.resolve(folder.uri.fsPath, "Lib", relative))
    ];

    let indexed = null;

    for (const filename of [...new Set(candidates)]) {
      try {
        await vscode.workspace.fs.stat(vscode.Uri.file(filename));
        const moduleDocument = await vscode.workspace.openTextDocument(vscode.Uri.file(filename));
        indexed = indexModuleExports(moduleDocument.getText());
        break;
      } catch (_) {
        // Try the next compiler-compatible lookup location.
      }
    }

    moduleCache.set(moduleName, indexed);
    return indexed;
  }

  for (let lineNumber = 0; lineNumber < lines.length; lineNumber++) {
    const line = lines[lineNumber];
    const match = line.match(/^\s*from\s+([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)*)\s+import\s+(.+?)\s*$/);
    if (!match) continue;

    const module = await loadModule(match[1]);
    if (!module) continue;

    const requested = match[2].split(",").map(value => {
      const parts = value.trim().match(/^([A-Za-z_]\w*|\*)\s*(?:as\s+([A-Za-z_]\w*))?$/);
      return parts ? { name: parts[1], alias: parts[2] || parts[1] } : null;
    }).filter(Boolean);

    for (const item of requested) {
      if (item.name !== "*" &&
          !module.functions.has(item.name) &&
          !module.classes.has(item.name) &&
          !module.variables.has(item.name)) {
        invalidImports.push({
          line: lineNumber,
          name: item.name,
          module: match[1]
        });
        continue;
      }

      const names = item.name === "*"
        ? [...module.functions.keys(), ...module.classes.keys(), ...module.variables.keys()]
        : [item.name];

      for (const name of names) {
        const alias = item.name === "*" ? name : item.alias;

        if (module.functions.has(name)) {
          functions.set(alias, module.functions.get(name));
        }

        if (module.classes.has(name)) {
          classes.set(alias, module.classes.get(name));
        }

        if (module.variables.has(name)) {
          variables.set(alias, module.variables.get(name));
        }
      }
    }
  }

  return { functions, classes, variables, invalidImports };
}


async function findModuleForCompletion(document, moduleName) {
  const relative = moduleName.replace(/\./g, path.sep) + ".mslc";
  const candidates = [
    path.resolve(path.dirname(document.uri.fsPath), relative),
    ...(vscode.workspace.workspaceFolders || []).map(folder =>
      path.resolve(folder.uri.fsPath, relative)
    ),
    ...(vscode.workspace.workspaceFolders || []).map(folder =>
      path.resolve(folder.uri.fsPath, "Lib", relative)
    )
  ];

  for (const filename of [...new Set(candidates)]) {
    try {
      await vscode.workspace.fs.stat(vscode.Uri.file(filename));
      const moduleDocument = await vscode.workspace.openTextDocument(vscode.Uri.file(filename));
      return indexModuleExports(moduleDocument.getText());
    } catch (_) {}
  }

  return null;
}

async function findWorkspaceModules() {
  const folders = vscode.workspace.workspaceFolders || [];
  const files = await vscode.workspace.findFiles("**/*.mslc");
  const modules = new Set();

  for (const file of files) {
    for (const folder of folders) {
      const relative = path.relative(folder.uri.fsPath, file.fsPath);

      if (relative.startsWith("..") || path.isAbsolute(relative)) continue;

      const name = relative
        .replace(/\.mslc$/i, "")
        .split(path.sep)
        .join(".");

      if (name) modules.add(name);
    }
  }

  return [...modules].sort();
}

function splitTopLevelArguments(source) {
  const result = [];
  let start = 0;
  let depth = 0;
  let quote = null;
  let escaped = false;

  for (let i = 0; i < source.length; i++) {
    const char = source[i];

    if (quote) {
      if (escaped) {
        escaped = false;
      } else if (char === "\\") {
        escaped = true;
      } else if (char === quote) {
        quote = null;
      }
      continue;
    }

    if (char === '"' || char === "'") {
      quote = char;
      continue;
    }

    if (char === "(" || char === "[" || char === "{") {
      depth++;
    } else if (char === ")" || char === "]" || char === "}") {
      depth = Math.max(0, depth - 1);
    } else if (char === "," && depth === 0) {
      const text = source.slice(start, i);
      if (text.trim()) result.push({ text, start });
      start = i + 1;
    }
  }

  const text = source.slice(start);
  if (text.trim()) result.push({ text, start });

  return result;
}

function activateInlayHints(context) {
  const provider = vscode.languages.registerInlayHintsProvider(
    { language: "mslc" },
    {
      async provideInlayHints(document) {
        const imported = await getImportedSymbols(document);
        const lines = document.getText().split(/\r?\n/);
        const hints = [];

        const localClasses = new Map();
        const globalObjects = new Map();
        const propertyClasses = new Map();
        const contexts = [];

        let currentClass = null;
        let currentCallable = null;

        const indentOf = line => {
          const prefix = line.match(/^[ \t]*/)[0];
          return prefix.replace(/\t/g, "    ").length;
        };

        // Build local class signatures and object/property types.
        for (let i = 0; i < lines.length; i++) {
          const line = lines[i];
          const trimmed = line.trim();
          const indent = indentOf(line);

          if (!trimmed || trimmed.startsWith("#")) {
            contexts[i] = {
              className: currentClass?.name,
              callable: currentCallable
            };
            continue;
          }

          if (/^end\s*$/.test(trimmed)) {
            if (currentCallable && indent === currentCallable.indent) {
              currentCallable = null;
            } else if (currentClass && indent === currentClass.indent) {
              currentClass = null;
              currentCallable = null;
            }

            contexts[i] = {
              className: currentClass?.name,
              callable: currentCallable
            };
            continue;
          }

          let m = line.match(
            /^\s*(?:export\s+)?create\s+(?:a|an)\s+class\s+called\s+([A-Za-z_]\w*)/
          );

          if (m) {
            currentClass = {
              name: m[1],
              indent,
              constructorParams: [],
              actions: []
            };
            localClasses.set(m[1], currentClass);
            propertyClasses.set(m[1], new Map());
            currentCallable = null;
            contexts[i] = { className: currentClass.name, callable: null };
            continue;
          }

          if (currentClass) {
            if (/^\s*constructor\s*$/.test(line)) {
              currentCallable = {
                type: "constructor",
                indent,
                className: currentClass.name,
                objects: new Map(),
                params: []
              };
              continue;
            }

            m = line.match(/^\s*action\s+([A-Za-z_]\w*)/);
            if (m) {
              currentCallable = {
                type: "action",
                name: m[1],
                indent,
                className: currentClass.name,
                objects: new Map(),
                params: []
              };
              currentClass.actions.push(currentCallable);
              continue;
            }
          }

          m = line.match(
            /^\s*receive\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*$/
          );

          if (m && currentCallable) {
            currentCallable.params = m[1].split(",").map(x => x.trim());

            if (currentCallable.type === "constructor") {
              currentClass.constructorParams = currentCallable.params;
            }
            continue;
          }

          m = line.match(
            /^\s*create\s+(?:a|an)\s+object\s+from\s+([A-Za-z_]\w*)(?:\s+with\b.*?)?\s+called\s+([A-Za-z_]\w*)/
          );

          if (m) {
            if (currentCallable) {
              currentCallable.objects.set(m[2], m[1]);
            } else {
              globalObjects.set(m[2], m[1]);
            }
          }

          m = line.match(
            /self's\s+([A-Za-z_]\w*)\s+as\s+([A-Za-z_]\w*)/
          );

          if (m && currentClass && currentCallable) {
            const objectClass = currentCallable.objects.get(m[2]);
            if (objectClass) {
              propertyClasses.get(currentClass.name).set(m[1], objectClass);
            }
          }

          contexts[i] = {
            className: currentClass?.name,
            callable: currentCallable
          };
        }

        const getClass = name =>
          localClasses.get(name) || imported.classes.get(name);

        const addHints = (lineNumber, text, start, params) => {
          if (!Array.isArray(params) || !params.length || !text?.trim()) return;

          const args = splitTopLevelArguments(text);

          for (let i = 0; i < Math.min(args.length, params.length); i++) {
            const arg = args[i];
            const value = arg.text.trim();

            if (!value || /^[A-Za-z_]\w*\s*:/.test(value)) continue;

            const leading = arg.text.length - arg.text.trimStart().length;
            const position = new vscode.Position(
              lineNumber,
              start + arg.start + leading
            );

            const hint = new vscode.InlayHint(
              position,
              params[i] + ":",
              vscode.InlayHintKind.Parameter
            );

            hint.paddingRight = true;
            hints.push(hint);
          }
        };

        for (let i = 0; i < lines.length; i++) {
          const line = lines[i];

          // Preserve ordinary function parameter hints.
          let m = line.match(
            /^\s*call\s+([A-Za-z_]\w*)\s+with\s+(.+?)\s*$/
          );

          if (m) {
            const data = scan(document, new vscode.Position(i, 0));
            const params =
              data.functions.get(m[1]) ||
              imported.functions.get(m[1]);

            addHints(i, m[2], line.indexOf(m[2]), params);
            continue;
          }

          // Constructor parameter hints.
          m = line.match(
            /^\s*create\s+(?:a|an)\s+object\s+from\s+([A-Za-z_]\w*)\s+with\s+(.+?)\s+called\s+[A-Za-z_]\w*\s*$/
          );

          if (m) {
            const cls = getClass(m[1]);
            addHints(
              i,
              m[2],
              line.indexOf(m[2]),
              cls?.constructorParams
            );
            continue;
          }

          // Action parameter hints.
          m = line.match(
            /^\s*tell\s+(self's\s+[A-Za-z_]\w*|[A-Za-z_]\w*)\s+to\s+([A-Za-z_]\w*)(?:\s+with\s+(.+?))?\s*$/
          );

          if (!m || !m[3]) continue;

          const receiver = m[1];
          const actionName = m[2];
          const context = contexts[i] || {};
          let className = null;

          if (receiver.startsWith("self's ")) {
            const propertyName = receiver.slice(7);
            className =
              propertyClasses.get(context.className)?.get(propertyName) ||
              null;
          } else {
            className =
              context.callable?.objects?.get(receiver) ||
              globalObjects.get(receiver) ||
              null;
          }

          const cls = className ? getClass(className) : null;
          const action = cls?.actions?.find(item => item.name === actionName);

          addHints(
            i,
            m[3],
            line.indexOf(m[3]),
            action?.params
          );
        }

        return hints;
      }
    }
  );

  context.subscriptions.push(provider);
}
function activateHover(context) {
  const hoverProvider = vscode.languages.registerHoverProvider(
    { language: "mslc", scheme: "file" },
    {
      provideHover(document, position) {
        const range = document.getWordRangeAtPosition(position, /[A-Za-z_]\w*/);
        if (!range) return null;

        const name = document.getText(range);
        const data = scan(document);
        const markdown = new vscode.MarkdownString();
        let found = false;

        const builtin = BUILTINS.find(item => item[0] === name);
        if (builtin) {
          markdown.appendMarkdown("### Built-in function: `" + name + "`\n\n");
          markdown.appendMarkdown("**Signature:** `" + builtin[1] + "`\n\n");
          markdown.appendMarkdown(builtin[2] + "\n\n");
          markdown.appendMarkdown("**Usage:** `call " + name + " with ...`");
          found = true;
        }

        const keyword = KEYWORDS.find(item => item[0] === name);
        if (!found && keyword) {
          markdown.appendMarkdown("### MSLC keyword: `" + name + "`\n\n");
          markdown.appendMarkdown(keyword[1]);
          found = true;
        }

        if (!found && data.functions.has(name)) {
          const params = data.functions.get(name);
          markdown.appendMarkdown("### User-defined function: `" + name + "`\n\n");
          markdown.appendMarkdown("**Parameters:** " + (params.length ? params.map(p => "`" + p + "`").join(", ") : "None") + "\n\n");
          markdown.appendMarkdown("Declared in this document.\n\n");
          markdown.appendMarkdown("**Usage:** `call " + name + (params.length ? " with " + params.join(", ") : "") + "`");
          found = true;
        }

        if (!found && data.classes.has(name)) {
          const actions = data.classes.get(name);
          markdown.appendMarkdown("### Class: `" + name + "`\n\n");
          markdown.appendMarkdown("Contains " + actions.length + " action(s).\n\n");
          for (const action of actions) {
            markdown.appendMarkdown("- `" + action.name + "(" + action.params.join(", ") + ")`\n");
          }
          found = true;
        }

        if (!found) {
          for (const [className, actions] of data.classes) {
            const action = actions.find(item => item.name === name);
            if (action) {
              markdown.appendMarkdown("### Action: `" + name + "`\n\n");
              markdown.appendMarkdown("**Class:** `" + className + "`\n\n");
              markdown.appendMarkdown("**Parameters:** " + (action.params.length ? action.params.map(p => "`" + p + "`").join(", ") : "None") + "\n\n");
              markdown.appendMarkdown("**Usage:** `tell objectName to " + name + (action.params.length ? " with " + action.params.join(", ") : "") + "`");
              found = true;
              break;
            }
          }
        }

        if (!found && data.objects.has(name)) {
          const className = data.objects.get(name);
          markdown.appendMarkdown("### Object: `" + name + "`\n\n");
          markdown.appendMarkdown("Instance of class `" + className + "`.\n\n");
          markdown.appendMarkdown("Use `tell " + name + " to ActionName` to call an action.");
          found = true;
        }

        return found ? new vscode.Hover(markdown, range) : null;
      }
    }
  );

  context.subscriptions.push(hoverProvider);
}


const diagnosticCollection = vscode.languages.createDiagnosticCollection("mslc");
const diagnosticTimers = new Map();

function createDiagnostic(document, line, start, end, code, message, severity) {
  const range = new vscode.Range(
    new vscode.Position(line, start),
    new vscode.Position(line, Math.max(start + 1, end))
  );

  const diagnostic = new vscode.Diagnostic(
    range,
    message,
    severity || vscode.DiagnosticSeverity.Error
  );

  diagnostic.code = code;
  diagnostic.source = "MSLC";
  return diagnostic;
}

async function validateDocument(document) {
  if (document.languageId !== "mslc") return;

  const importedSymbols = await getImportedSymbols(document);
  const diagnostics = [];
  const lines = document.getText().split(/\r?\n/);
  const blocks = [];

  const report = (line, code, message, token) => {
    const original = lines[line] || "";
    const index = token ? original.indexOf(token) : original.trimStart().length;
    const start = Math.max(0, index);
    diagnostics.push(createDiagnostic(
      document,
      line,
      start,
      Math.max(start + 1, start + (token ? token.length : 1)),
      code,
      message
    ));
  };

  for (const invalid of importedSymbols.invalidImports || []) {
    report(
      invalid.line,
      "E1115",
      "Module '" + invalid.module + "' does not export '" + invalid.name + "'.",
      invalid.name
    );
  }

  for (let i = 0; i < lines.length; i++) {
    const original = lines[i];
    const content = original.replace(/#.*$/, "").trim();

    if (!content) continue;

    if (/^end\s*$/.test(content)) {
      if (blocks.length === 0) {
        report(i, "E1001", "Unexpected 'end'. There is no open block to close.", "end");
      } else {
        blocks.pop();
      }
      continue;
    }

    if (/^(?:export\s+)?create\s+(?:a|an)\s+class\b/.test(content)) {
      if (!/^(?:export\s+)?create\s+(?:a|an)\s+class\s+called\s+[A-Za-z_]\w*$/.test(content)) {
        report(i, "E1101", "Invalid class declaration. Expected: create a class called ClassName.", "class");
      } else {
        blocks.push({ type: "class", line: i });
      }
      continue;
    }

    if (/^(?:export\s+)?create\s+(?:a|an)\s+function\b/.test(content)) {
      if (!/^(?:export\s+)?create\s+(?:a|an)\s+function\s+called\s+[A-Za-z_]\w*$/.test(content)) {
        report(i, "E1102", "Invalid function declaration. Expected: create a function called functionName.", "function");
      } else {
        blocks.push({ type: "function", line: i });
      }
      continue;
    }

    if (/^action\b/.test(content)) {
      if (!/^action\s+[A-Za-z_]\w*$/.test(content)) {
        report(i, "E1103", "Invalid action declaration. Expected an action name.", "action");
      } else {
        blocks.push({ type: "action", line: i });
      }
      continue;
    }

    if (/^constructor\b/.test(content)) {
      if (!/^constructor\s*$/.test(content)) {
        report(i, "E1104", "A constructor declaration must be written as 'constructor'.", "constructor");
      } else {
        blocks.push({ type: "constructor", line: i });
      }
      continue;
    }

    if (/^remember\b/.test(content)) {
      if (!/^remember\s+[A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*\s+as\s+\S/.test(content)) {
        report(i, "E1105", "Invalid variable declaration. Expected: remember name as expression.", "remember");
      }
      continue;
    }

    if (/^receive\b/.test(content)) {
      if (!/^receive\s+[A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*$/.test(content)) {
        report(i, "E1106", "Invalid parameter declaration. Expected: receive name or receive name1, name2.", "receive");
      }
      continue;
    }

    if (/^if\b/.test(content)) {
      if (!/^if\s+.+\s+then\s*$/.test(content)) {
        report(i, "E1107", "Invalid conditional. Expected: if condition then.", "if");
      } else {
        blocks.push({ type: "if", line: i });
      }
      continue;
    }

    if (/^repeat\b/.test(content)) {
      if (!/^repeat\s+.+\s+times\s*$/.test(content)) {
        report(i, "E1108", "Invalid repeat loop. Expected: repeat count times.", "repeat");
      } else {
        blocks.push({ type: "repeat", line: i });
      }
      continue;
    }

    if (/^while\b/.test(content)) {
      if (!/^while\s+.+\s+do\s*$/.test(content)) {
        report(i, "E1109", "Invalid while loop. Expected: while condition do.", "while");
      } else {
        blocks.push({ type: "while", line: i });
      }
      continue;
    }

    if (/^tell\b/.test(content)) {
      if (!/^tell\s+(?:[A-Za-z_]\w*|self's\s+[A-Za-z_]\w*)\s+to\s+[A-Za-z_]\w*(?:\s+with\s+.+)?$/.test(content)) {
        report(i, "E1110", "Invalid action call. Expected: tell objectName to ActionName, optionally followed by with arguments.", "tell");
      }
      continue;
    }

    if (/^call\b/.test(content)) {
      if (!/^call\s+[A-Za-z_]\w*(?:\s+with\s+.+)?$/.test(content)) {
        report(i, "E1111", "Invalid function call. Expected: call functionName, optionally followed by with arguments.", "call");
      }
      continue;
    }

    if (/^from\b/.test(content)) {
      if (!/^from\s+[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)*\s+import\s+(?:\*|[A-Za-z_]\w*(?:\s+as\s+[A-Za-z_]\w*)?)(?:\s*,\s*[A-Za-z_]\w*(?:\s+as\s+[A-Za-z_]\w*)?)*$/.test(content)) {
        report(i, "E1112", "Invalid import. Expected: from Module import name, optionally using as alias.", "from");
      }
      continue;
    }

    if (/^set\b/.test(content)) {
      if (!/^set\s+self's\s+[A-Za-z_]\w*\s+as\s+.+$/.test(content)) {
        report(i, "E1113", "Invalid property assignment. Expected: set self's property as expression.", "set");
      }
      continue;
    }

    if (/^export\b/.test(content) &&
        !/^export\s+(?:create\s+(?:a|an)\s+(?:function|class)\b|remember\b)/.test(content)) {
      report(i, "E1114", "Export must precede a function, class, or variable declaration.", "export");
      continue;
    }

    const recognizedStatement =
      /^otherwise\s*$/.test(content) ||
      /^(?:break|continue)\s*$/.test(content) ||
      /^return(?:\s+.+)?$/.test(content) ||
      /^show\s+.+$/.test(content) ||
      /^@noself\s*$/.test(content) ||
      /^create\s+an?\s+object\s+from\s+[A-Za-z_]\w*(?:\s+with\s+.+)?\s+called\s+[A-Za-z_]\w*$/.test(content) ||
      /^export\s+remember\s+[A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*\s+as\s+.+$/.test(content) ||
      /^export\s+create\s+(?:a|an)\s+(?:function|class)\s+called\s+[A-Za-z_]\w*$/.test(content);

    if (!recognizedStatement) {
      const token = content.match(/^[^\s]+/);
      report(
        i,
        "E1130",
        "Unrecognized MSLC statement. This line does not match a supported statement syntax.",
        token ? token[0] : content
      );
    }
  }

  for (const block of blocks) {
    const line = lines.length - 1;
    const text = lines[line] || "";

    diagnostics.push(createDiagnostic(
      document,
      line,
      text.length,
      text.length,
      "E1002",
      "Missing 'end' to close " + block.type +
        " declared on line " + (block.line + 1) + "."
    ));
  }


  const semanticLines = lines.map(line => line.replace(/#.*$/, "").trim());
  const declaredFunctions = new Map();
  const declaredClasses = new Map();
  const declaredObjects = new Map();
  const declarationStack = [];
  let currentClass = null;

  const semanticReport = (line, code, message, token) => {
    const original = lines[line] || "";
    const index = token ? original.indexOf(token) : original.trimStart().length;
    const start = Math.max(0, index);
    diagnostics.push(createDiagnostic(
      document, line, start,
      Math.min(original.length, start + Math.max(1, token ? token.length : 1)),
      code, message
    ));
  };

  for (let i = 0; i < semanticLines.length; i++) {
    const content = semanticLines[i];
    if (!content) continue;

    const activeCallable = [...declarationStack].reverse().find(
      block => ["function", "action", "constructor"].includes(block.type)
    );

    if (/^receive\b/.test(content)) {
      const isImmediateReceive =
        activeCallable &&
        declarationStack[declarationStack.length - 1] === activeCallable &&
        activeCallable.canReceive &&
        !activeCallable.receiveSeen &&
        /^receive\s+[A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*\s*$/.test(content);

      if (!isImmediateReceive) {
        semanticReport(
          i,
          "E1133",
          "A callable may have only one receive statement, immediately after its declaration.",
          "receive"
        );
      } else {
        activeCallable.receiveSeen = true;
        activeCallable.params = content
          .replace(/^receive\s+/, "")
          .split(",")
          .map(name => name.trim());
      }

      continue;
    }

    if (
      activeCallable &&
      declarationStack[declarationStack.length - 1] === activeCallable
    ) {
      activeCallable.canReceive = false;
    }

    if (/^return(?:\s|$)/.test(content)) {
      if (
        !activeCallable ||
        !["function", "action"].includes(activeCallable.type)
      ) {
        semanticReport(
          i,
          "E1137",
          "A return statement must be inside a function.",
          "return"
        );
      } else {
        activeCallable.returnSeen = true;
      }
    }

    if (/^end\s*$/.test(content)) {
      const closed = declarationStack.pop();

      if (closed && closed.type === "class") currentClass = null;


      continue;
    }

    if (/^if\s+.+\s+then\s*$/.test(content)) {
      declarationStack.push({ type: "if" });
      continue;
    }

    if (/^repeat\s+.+\s+times\s*$/.test(content)) {
      declarationStack.push({ type: "repeat" });
      continue;
    }

    if (/^while\s+.+\s+do\s*$/.test(content)) {
      declarationStack.push({ type: "while" });
      continue;
    }

    const classMatch = content.match(/^(?:export\s+)?create\s+(?:a|an)\s+class\s+called\s+([A-Za-z_]\w*)$/);
    if (classMatch) {
      const name = classMatch[1];
      if (declaredClasses.has(name)) {
        semanticReport(i, "E1120", "Class '" + name + "' is declared more than once.", name);
      } else {
        declaredClasses.set(name, { line: i, actions: new Set() });
      }
      currentClass = name;
      declarationStack.push({ type: "class", name });
      continue;
    }

    const functionMatch = content.match(/^(?:export\s+)?create\s+(?:a|an)\s+function\s+called\s+([A-Za-z_]\w*)$/);
    if (functionMatch) {
      const name = functionMatch[1];
      const functionInfo = {
        type: "function",
        name,
        line: i,
        params: [],
        receiveSeen: false,
        canReceive: true,
        returnSeen: false
      };

      if (declaredFunctions.has(name)) {
        semanticReport(i, "E1121", "Function '" + name + "' is declared more than once.", name);
      } else {
        declaredFunctions.set(name, functionInfo);
      }

      declarationStack.push(functionInfo);
      continue;
    }

    const actionMatch = content.match(/^action\s+([A-Za-z_]\w*)$/);
    if (actionMatch && currentClass && declaredClasses.has(currentClass)) {
      const name = actionMatch[1];
      const actions = declaredClasses.get(currentClass).actions;
      if (actions.has(name)) {
        semanticReport(i, "E1122", "Action '" + name + "' is declared more than once in class '" + currentClass + "'.", name);
      } else {
        actions.add(name);
      }
      declarationStack.push({ type: "action", name, receiveSeen: false, canReceive: true });
      continue;
    }

    if (/^constructor\s*$/.test(content)) {
      declarationStack.push({ type: "constructor", receiveSeen: false, canReceive: true });
      continue;
    }

    const objectMatch = content.match(/^create\s+an?\s+object\s+from\s+([A-Za-z_]\w*)(?:\s+with\s+.+)?\s+called\s+([A-Za-z_]\w*)$/);
    if (objectMatch) {
      const className = objectMatch[1];
      const objectName = objectMatch[2];

      if (declaredObjects.has(objectName)) {
        semanticReport(i, "E1123", "Object '" + objectName + "' is declared more than once.", objectName);
      } else {
        declaredObjects.set(objectName, { className, line: i });
      }
    }
  }

  const builtinNames = new Set(
    (Array.isArray(BUILTINS) ? BUILTINS : [])
      .map(item => typeof item === "string" ? item : item && item[0])
      .filter(Boolean)
  );

  const knownNames = new Set(builtinNames);

  for (const name of importedSymbols.functions.keys()) knownNames.add(name);
  for (const name of importedSymbols.classes.keys()) knownNames.add(name);
  for (const name of importedSymbols.variables.keys()) knownNames.add(name);

  // Recognize declared objects.
  for (const name of declaredObjects.keys()) {
    knownNames.add(name);
  }

  // Recognize actions declared in local classes.
  for (const classInfo of declaredClasses.values()) {
    for (const actionName of classInfo.actions) {
      knownNames.add(actionName);
    }
  }

  // Recognize actions declared in imported classes.
  for (const classInfo of importedSymbols.classes.values()) {
    for (const action of classInfo.actions || []) {
      knownNames.add(action.name);
    }
  }

  const reservedWords = new Set([
    "true", "false", "and", "or", "not", "is", "greater", "less",
    "plus", "minus",
    "than", "ask", "with", "default", "str", "string", "int",
    "integer", "long", "char", "float", "double", "bool", "boolean",
    "call", "tell", "to", "self"
  ]);

  const expressionPatterns = [
    /^(?:export\s+)?remember\s+[A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*\s+as\s+(.+)$/,
    /^show\s+(.+)$/,
    /^return\s+(.+)$/,
    /^call\s+[A-Za-z_]\w*\s+with\s+(.+)$/,
    /^if\s+(.+)\s+then\s*$/,
    /^while\s+(.+)\s+do\s*$/,
    /^repeat\s+(.+)\s+times\s*$/,
    /^set\s+self's\s+[A-Za-z_]\w*\s+as\s+(.+)$/,
    /^create\s+an?\s+object\s+from\s+[A-Za-z_]\w*\s+with\s+(.+)\s+called\s+[A-Za-z_]\w*$/
  ];

  for (let i = 0; i < semanticLines.length; i++) {
    const content = semanticLines[i];
    if (!content) continue;

    let expression = null;
    for (const pattern of expressionPatterns) {
      const match = content.match(pattern);
      if (match) {
        expression = match[1].trim();
        break;
      }
    }

    let stringQuote = null;
    let stringEscaped = false;
    let incompleteEscape = false;

    for (let j = 0; j < content.length; j++) {
      const char = content[j];

      if (stringQuote !== null) {
        if (stringEscaped) {
          stringEscaped = false;
        } else if (char === "\\") {
          stringEscaped = true;
        } else if (char === stringQuote) {
          stringQuote = null;
        }
      } else if (char === '"' || (
        char === "'" &&
        !(content[j + 1] === "s" &&
          !/[A-Za-z0-9_]/.test(content[j + 2] || ""))
      )) {
        stringQuote = char;
      }
    }

    incompleteEscape = stringQuote !== null && stringEscaped;

    if (incompleteEscape) {
      semanticReport(
        i,
        "E1131",
        "Incomplete escape sequence. Expected a character after the backslash.",
        "\\\\"
      );
      continue;
    }

    if (expression !== null) {
      // Validate ask syntax and literal default types.
      const askMatch = expression.match(/\bask\b([\s\S]*)$/);

      if (askMatch) {
        const askTail = askMatch[1].trim();
        const askSyntax = askTail.match(
          /^("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')(?:\s+with\s+(str|string|int|integer|long|char|float|double|bool|boolean))?(?:\s+default\s+(.+))?$/i
        );

        if (!askSyntax) {
          semanticReport(
            i,
            "E1138",
            'Invalid ask syntax. Expected: ask "Prompt" with integer default 1.',
            "ask"
          );
        } else {
          const inputType = (askSyntax[2] || "").toLowerCase();
          const defaultValue = askSyntax[3] ? askSyntax[3].trim() : null;

          if (defaultValue !== null) {
            const isString = /^(?:"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')$/.test(defaultValue);
            const isNumber = /^[+-]?\d+(?:\.\d+)?$/.test(defaultValue);
            const isBoolean = /^(true|false)$/i.test(defaultValue);
            const isChar = /^(?:"(?:\\.|[^"\\])"|'(?:\\.|[^'\\])')$/.test(defaultValue);

            let typeMismatch = false;

            if (["int", "integer", "long", "float", "double"].includes(inputType)) {
              typeMismatch = isString || isBoolean || (!isNumber && !/^[A-Za-z_]\w*$/.test(defaultValue));
            } else if (["str", "string"].includes(inputType)) {
              typeMismatch = !isString && !/^[A-Za-z_]\w*$/.test(defaultValue);
            } else if (["bool", "boolean"].includes(inputType)) {
              typeMismatch = isString || isNumber || (!isBoolean && !/^[A-Za-z_]\w*$/.test(defaultValue));
            } else if (inputType === "char") {
              typeMismatch = isString && !isChar;
            }

            if (typeMismatch) {
              semanticReport(
                i,
                "E1138",
                "The default value does not match the input type '" + inputType + "'.",
                defaultValue
              );
            }
          }
        }
      }
      const withoutStrings = expression.replace(
        /"(?:\\.|[^"\\])*"/g,
        "0"
      );

      const invalidPossessive = /'(?!s\s+[A-Za-z_]\w*)/.test(withoutStrings);

      if (invalidPossessive) {
        semanticReport(
          i,
          "E1131",
          "Invalid apostrophe. Expected a possessive member access such as self's name.",
          "'"
        );
        continue;
      }

      if (
        !withoutStrings.trim() ||
        /(?:[+\-*\/%^]|==|!=|>=|<=|>|<|,|\band\b|\bor\b|\bnot\b|\bthan\b)\s*$/.test(withoutStrings) ||
        /^(?:[+\-*\/%^]|==|!=|>=|<=|>|<)/.test(withoutStrings.trim()) ||
        /(?:<|>)\s*(?!than\b)(?=\S)/.test(withoutStrings) ||
        /\b(?:greater|less)\s*(?!than\b)(?=\S)/.test(withoutStrings) ||
        /(?:"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')\s+(?!plus\b|minus\b|with\b|default\b)[A-Za-z_]\w*/.test(expression)
      ) {
        semanticReport(
          i,
          "E1131",
          "Invalid or incomplete expression. Check that every operator has the required operands.",
          expression.slice(0, 12)
        );
      } else {
        const identifiers = /[A-Za-z_]\w*/g;
        let identifier;

        while ((identifier = identifiers.exec(withoutStrings)) !== null) {
          const name = identifier[0];
          const before = withoutStrings.slice(0, identifier.index);

          if (
            reservedWords.has(name) ||
            knownNames.has(name) ||
            /\bcall\s+$/.test(before) ||
            /\.\s*$/.test(before) ||
            /'s\s*$/.test(before) ||
            /'$/.test(before)
          ) continue;

          semanticReport(
            i,
            "E1132",
            "Identifier '" + name + "' is not declared or imported.",
            name
          );
        }
      }
    }

    let declaration;

    declaration = content.match(/^(?:export\s+)?remember\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s+as\b/);
    if (declaration) {
      declaration[1].split(",").forEach(name => knownNames.add(name.trim()));
    }

    declaration = content.match(/^receive\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*$/);
    if (declaration) {
      declaration[1].split(",").forEach(name => knownNames.add(name.trim()));
    }

    declaration = content.match(/^(?:export\s+)?create\s+(?:a|an)\s+function\s+called\s+([A-Za-z_]\w*)$/);
    if (declaration) knownNames.add(declaration[1]);

    declaration = content.match(/^(?:export\s+)?create\s+(?:a|an)\s+class\s+called\s+([A-Za-z_]\w*)$/);
    if (declaration) knownNames.add(declaration[1]);

    declaration = content.match(/^create\s+an?\s+object\s+from\s+[A-Za-z_]\w*(?:\s+with\s+.+)?\s+called\s+([A-Za-z_]\w*)$/);
    if (declaration) knownNames.add(declaration[1]);

    declaration = content.match(/^from\s+[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)*\s+import\s+(.+)$/);
    if (declaration) {
      for (const item of declaration[1].split(",")) {
        const imported = item.trim().match(/^([A-Za-z_]\w*)(?:\s+as\s+([A-Za-z_]\w*))?$/);
        if (imported) knownNames.add(imported[2] || imported[1]);
      }
    }
  }
  for (let i = 0; i < semanticLines.length; i++) {
    const content = semanticLines[i];
    if (!content) continue;

    const objectMatch = content.match(/^create\s+an?\s+object\s+from\s+([A-Za-z_]\w*)(?:\s+with\s+.+)?\s+called\s+([A-Za-z_]\w*)$/);
    if (objectMatch) {
      const className = objectMatch[1];
      if (!declaredClasses.has(className) && !importedSymbols.classes.has(className)) {
        semanticReport(i, "E1124", "Class '" + className + "' is not defined.", className);
      }
    }

    const tellMatch = content.match(/^tell\s+([A-Za-z_]\w*(?:'s\s+[A-Za-z_]\w*)?)\s+to\s+([A-Za-z_]\w*)/);
    if (tellMatch) {
      const objectName = tellMatch[1];
      const actionName = tellMatch[2];

      if (objectName.startsWith("self's ")) {
        continue;
      }
      const objectInfo = declaredObjects.get(objectName);

      if (!objectInfo) {
        semanticReport(i, "E1125", "Object '" + objectName + "' is not defined.", objectName);
      } else {
        const classInfo = declaredClasses.get(objectInfo.className);
        const importedClass = importedSymbols.classes.get(objectInfo.className);
        const availableActions = classInfo
          ? classInfo.actions
          : importedClass
            ? new Set(importedClass.actions.map(action => action.name))
            : null;

        if (availableActions && !availableActions.has(actionName)) {
          semanticReport(i, "E1126", "Class '" + objectInfo.className + "' does not define action '" + actionName + "'.", actionName);
        }
      }
    }

    const callMatch = content.match(
      /^call\s+([A-Za-z_]\w*)\b(?:\s+with(?:\s+(.*))?)?$/
    );

    if (callMatch) {
      const functionName = callMatch[1];
      const functionInfo = declaredFunctions.get(functionName) ||
        (importedSymbols.functions.has(functionName)
          ? { params: importedSymbols.functions.get(functionName) }
          : null);

      if (!functionInfo && !builtinNames.has(functionName)) {
        semanticReport(
          i,
          "E1127",
          "Function '" + functionName + "' is not defined.",
          functionName
        );
      } else if (functionInfo) {
        const argumentText = callMatch[2] || "";
        const argumentCount = splitTopLevelArguments(argumentText).length;
        const parameterCount = functionInfo.params.length;

        if (argumentCount < parameterCount) {
          semanticReport(
            i,
            "E1134",
            "Function '" + functionName + "' expects " +
              parameterCount + " argument(s), but received " +
              argumentCount + ".",
            functionName
          );
        } else if (argumentCount > parameterCount) {
          semanticReport(
            i,
            "E1135",
            "Function '" + functionName + "' accepts " +
              parameterCount + " argument(s), but received " +
              argumentCount + ".",
            functionName
          );
        }
      }
    }
  }

  diagnosticCollection.set(document.uri, diagnostics);
}

function scheduleValidation(document) {
  if (diagnosticTimers.has(document.uri.toString())) {
    clearTimeout(diagnosticTimers.get(document.uri.toString()));
  }

  const key = document.uri.toString();
  const timer = setTimeout(() => {
    diagnosticTimers.delete(key);
    validateDocument(document);
  }, 250);

  diagnosticTimers.set(key, timer);
}

function activateDiagnosticHover(context) {
  const explanations = {
    E1001: "An `end` statement was found without a matching open block. Remove the extra `end` or correct the block structure.",
    E1002: "A block was opened but not closed. Add an `end` statement to close it.",
    E1101: "The class declaration is malformed. Use `create a class called ClassName`.",
    E1102: "The function declaration is malformed. Use `create a function called functionName`.",
    E1103: "The action declaration needs a valid name. Use `action actionName`.",
    E1104: "A constructor must be declared using `constructor`.",
    E1105: "The variable declaration is malformed. Use `remember name as expression`.",
    E1106: "The parameter declaration is malformed. Use `receive name` or `receive name1, name2`.",
    E1107: "The conditional is malformed. Include a condition followed by `then`.",
    E1108: "The repeat loop is malformed. Include a repetition expression followed by `times`.",
    E1109: "The while loop is malformed. Include a condition followed by `do`.",
    E1110: "The action call is malformed. Use `tell objectName to ActionName`.",
    E1111: "The function call is malformed. Use `call functionName`.",
    E1112: "The import statement is malformed. Use `from Module import name`.",
    E1113: "The property assignment is malformed. Use `set self's property as expression`.",
    E1114: "Only supported declarations can be exported: functions, classes, and variables.",
    E1120: "This class name has already been declared in the document. Choose a unique class name.",
    E1121: "This function name has already been declared in the document. Choose a unique function name.",
    E1122: "This action name is duplicated inside the same class. Choose a unique action name.",
    E1123: "This object name has already been declared. Choose a unique object name.",
    E1124: "The class used to create this object was not found. Declare the class or correct its name.",
    E1125: "The object used in this action call was not found. Create the object or correct its name.",
    E1126: "The requested action was not found in this object's class. Check the action name and class declaration.",
    E1127: "The function was not found. Declare the function, import it, or correct its name.",
    E1130: "This line does not match a supported MSLC statement.",
    E1131: "The expression is incomplete or malformed.",
    E1132: "This identifier is not declared or imported.",
    E1134: "The function call is missing one or more required arguments.",
    E1135: "The function call supplies more arguments than the function accepts.",
    E1137: "A return statement must be inside a function.",
    E1138: "Check the ask prompt, type, default keyword, and default value. The default literal must match the declared input type."
  };

  const provider = vscode.languages.registerHoverProvider(
    { language: "mslc" },
    {
      provideHover(document, position) {
        const diagnostics = diagnosticCollection.get(document.uri) || [];

        const matching = diagnostics.filter(diagnostic =>
          diagnostic.range.contains(position) ||
          (
            diagnostic.range.isEmpty &&
            diagnostic.range.start.line === position.line &&
            diagnostic.range.start.character === position.character
          )
        );

        if (!matching.length) return undefined;

        const markdown = new vscode.MarkdownString();
        markdown.isTrusted = false;
        markdown.supportHtml = false;

        for (const diagnostic of matching) {
          const code = typeof diagnostic.code === "object"
            ? diagnostic.code.value
            : diagnostic.code;

          const severity = diagnostic.severity === vscode.DiagnosticSeverity.Warning
            ? "Warning"
            : diagnostic.severity === vscode.DiagnosticSeverity.Information
              ? "Information"
              : "Error";

          markdown.appendMarkdown(`### MSLC ${severity}\n\n`);
          markdown.appendMarkdown(`**Code:** \`${code || "MSLC"}\`\n\n`);
          markdown.appendMarkdown(`**Problem:** ${diagnostic.message}\n\n`);
          markdown.appendMarkdown(
            `**Explanation:** ${explanations[code] || "Review this statement and correct the reported issue."}\n\n`
          );
          markdown.appendMarkdown("---\n\n");
        }

        return new vscode.Hover(markdown);
      }
    }
  );

  context.subscriptions.push(provider);
}

function activateDiagnosticCodeActions(context) {
  const provider = vscode.languages.registerCodeActionsProvider(
    { language: "mslc" },
    {
      provideCodeActions(document, range, actionContext) {
        const actions = [];

        for (const diagnostic of actionContext.diagnostics) {
          const code = typeof diagnostic.code === "object"
            ? diagnostic.code.value
            : diagnostic.code;

          const line = diagnostic.range.start.line;
          const original = document.lineAt(line).text;
          const trimmed = original.trim();

          const addFix = (title, edit) => {
            const action = new vscode.CodeAction(
              title,
              vscode.CodeActionKind.QuickFix
            );
            action.diagnostics = [diagnostic];
            action.edit = new vscode.WorkspaceEdit();
            edit(action.edit);
            action.isPreferred = true;
            actions.push(action);
          };

          if (code === "E1001") {
            addFix("Remove unexpected 'end'", edit => {
              const endLine = line + 1 < document.lineCount
                ? line + 1
                : line;
              const endCharacter = line + 1 < document.lineCount
                ? 0
                : original.length;

              edit.delete(
                document.uri,
                new vscode.Range(line, 0, endLine, endCharacter)
              );
            });
          }

          if (code === "E1002") {
            addFix("Insert missing 'end'", edit => {
              const lastLine = document.lineCount - 1;
              const lastText = document.lineAt(lastLine).text;
              const position = new vscode.Position(
                lastLine,
                lastText.length
              );
              edit.insert(
                document.uri,
                position,
                (lastText.length ? "\n" : "") + "end"
              );
            });
          }

          if (code === "E1102") {
            const match = trimmed.match(/\bfunction\s+(?:called\s+)?([A-Za-z_]\w*)?/);
            const name = match && match[1] ? match[1] : "functionName";

            addFix("Correct function declaration", edit => {
              edit.replace(
                document.uri,
                document.lineAt(line).range,
                original.replace(trimmed, `create a function called ${name}`)
              );
            });
          }

          if (code === "E1101") {
            const match = trimmed.match(/\bclass\s+(?:called\s+)?([A-Za-z_]\w*)?/);
            const name = match && match[1] ? match[1] : "ClassName";

            addFix("Correct class declaration", edit => {
              edit.replace(
                document.uri,
                document.lineAt(line).range,
                original.replace(trimmed, `create a class called ${name}`)
              );
            });
          }

          const suffixFixes = {
            E1107: { suffix: "then", keyword: "if" },
            E1108: { suffix: "times", keyword: "repeat" },
            E1109: { suffix: "do", keyword: "while" }
          };

          const suffix = suffixFixes[code];
          if (suffix && new RegExp("^" + suffix.keyword + "\\s+.+$", "i").test(trimmed)) {
            const commentIndex = original.indexOf("#");
            const insertionIndex = commentIndex >= 0
              ? original.slice(0, commentIndex).trimEnd().length
              : original.trimEnd().length;

            addFix(`Insert missing '${suffix.suffix}'`, edit => {
              edit.insert(
                document.uri,
                new vscode.Position(line, insertionIndex),
                ` ${suffix.suffix}`
              );
            });
          }
        }

        return actions;
      }
    },
    vscode.CodeActionKind.QuickFix
  );

  context.subscriptions.push(provider);
}

function activateDiagnostics(context) {
  context.subscriptions.push(diagnosticCollection);

  for (const document of vscode.workspace.textDocuments) {
    if (document.languageId === "mslc") {
      scheduleValidation(document);
    }
  }

  context.subscriptions.push(
    vscode.workspace.onDidOpenTextDocument(document => {
      if (document.languageId === "mslc") {
        scheduleValidation(document);
      }
    })
  );

  context.subscriptions.push(
    vscode.workspace.onDidChangeTextDocument(event => {
      if (event.document.languageId === "mslc") {
        scheduleValidation(event.document);
      }
    })
  );

  context.subscriptions.push(
    vscode.workspace.onDidCloseTextDocument(document => {
      const key = document.uri.toString();

      if (diagnosticTimers.has(key)) {
        clearTimeout(diagnosticTimers.get(key));
        diagnosticTimers.delete(key);
      }

      diagnosticCollection.delete(document.uri);
    })
  );
}


// MSLC_NAVIGATION_FEATURES

function activateFolding(context) {
  const provider = vscode.languages.registerFoldingRangeProvider(
    { language: "mslc" },
    {
      provideFoldingRanges(document) {
        const ranges = [];
        const stack = [];

        for (let i = 0; i < document.lineCount; i++) {
          const line = document.lineAt(i).text.trim();

          if (!line || line.startsWith("#")) continue;

          let type = null;

          if (/^(?:export\s+)?create\s+(?:a|an)\s+class\s+called\b/i.test(line)) {
            type = "region";
          } else if (/^(?:export\s+)?create\s+(?:a|an)\s+function\s+called\b/i.test(line)) {
            type = "region";
          } else if (/^action\s+[A-Za-z_]\w*/i.test(line)) {
            type = "region";
          } else if (/^constructor\s*$/i.test(line)) {
            type = "region";
          } else if (/^if\b.*\bthen\s*$/i.test(line)) {
            type = "region";
          } else if (/^repeat\b.*\btimes\s*$/i.test(line)) {
            type = "region";
          } else if (/^while\b.*\bdo\s*$/i.test(line)) {
            type = "region";
          }

          if (type) {
            stack.push({ line: i, type });
            continue;
          }

          if (/^end\s*$/i.test(line) && stack.length) {
            const opening = stack.pop();
            if (i > opening.line + 1) {
              ranges.push(
                new vscode.FoldingRange(
                  opening.line,
                  i,
                  vscode.FoldingRangeKind.Region
                )
              );
            }
          }
        }

        return ranges;
      }
    }
  );

  context.subscriptions.push(provider);
}

function activateDocumentSymbols(context) {
  const provider = vscode.languages.registerDocumentSymbolProvider(
    { language: "mslc" },
    {
      provideDocumentSymbols(document) {
        const roots = [];
        const blocks = [];
        const symbolBlocks = [];

        const makeSymbol = (name, detail, kind, line) => {
          const pos = new vscode.Position(line, 0);
          const symbol = new vscode.DocumentSymbol(
            name,
            detail,
            kind,
            new vscode.Range(pos, pos),
            new vscode.Range(pos, pos)
          );
          return symbol;
        };

        const currentParent = () => {
          for (let i = symbolBlocks.length - 1; i >= 0; i--) {
            if (symbolBlocks[i].symbol) return symbolBlocks[i].symbol;
          }
          return null;
        };

        const addSymbol = symbol => {
          const parent = currentParent();
          if (parent) parent.children.push(symbol);
          else roots.push(symbol);
        };

        for (let i = 0; i < document.lineCount; i++) {
          const raw = document.lineAt(i).text;
          const line = raw.trim();

          if (!line || line.startsWith("#")) continue;

          if (/^end\s*$/i.test(line)) {
            const block = blocks.pop();
            if (block && block.symbol) {
              const end = document.lineAt(i).range.end;
              block.symbol.range = new vscode.Range(
                new vscode.Position(block.start, 0),
                end
              );
            }

            if (block && block.symbol) {
              const index = symbolBlocks.lastIndexOf(block);
              if (index >= 0) symbolBlocks.splice(index, 1);
            }
            continue;
          }

          let match = line.match(
            /^(?:export\s+)?create\s+(?:a|an)\s+class\s+called\s+([A-Za-z_]\w*)/i
          );

          if (match) {
            const symbol = makeSymbol(
              match[1], "MSLC class", vscode.SymbolKind.Class, i
            );
            addSymbol(symbol);
            const block = { start: i, symbol, type: "class" };
            blocks.push(block);
            symbolBlocks.push(block);
            continue;
          }

          match = line.match(
            /^(?:export\s+)?create\s+(?:a|an)\s+function\s+called\s+([A-Za-z_]\w*)/i
          );

          if (match) {
            const symbol = makeSymbol(
              match[1], "MSLC function", vscode.SymbolKind.Function, i
            );
            addSymbol(symbol);
            const block = { start: i, symbol, type: "function" };
            blocks.push(block);
            symbolBlocks.push(block);
            continue;
          }

          match = line.match(/^action\s+([A-Za-z_]\w*)/i);
          if (match) {
            const symbol = makeSymbol(
              match[1], "MSLC action", vscode.SymbolKind.Method, i
            );
            addSymbol(symbol);
            const block = { start: i, symbol, type: "action" };
            blocks.push(block);
            symbolBlocks.push(block);
            continue;
          }

          if (/^constructor\s*$/i.test(line)) {
            const symbol = makeSymbol(
              "constructor", "MSLC constructor", vscode.SymbolKind.Constructor, i
            );
            addSymbol(symbol);
            const block = { start: i, symbol, type: "constructor" };
            blocks.push(block);
            symbolBlocks.push(block);
            continue;
          }

          match = line.match(
            /^(?:export\s+)?remember\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s+as\b/i
          );

          if (match) {
            for (const name of match[1].split(",").map(x => x.trim())) {
              addSymbol(
                makeSymbol(
                  name, "MSLC variable", vscode.SymbolKind.Variable, i
                )
              );
            }
          }

          // Track non-symbol blocks too, so nested `end` statements
          // close the correct declaration.
          if (/^if\b.*\bthen\s*$/i.test(line)) {
            blocks.push({ start: i, type: "if" });
          } else if (/^repeat\b.*\btimes\s*$/i.test(line)) {
            blocks.push({ start: i, type: "repeat" });
          } else if (/^while\b.*\bdo\s*$/i.test(line)) {
            blocks.push({ start: i, type: "while" });
          }
        }

        // Close unfinished symbols at the end of the document.
        for (const block of blocks) {
          if (block.symbol) {
            block.symbol.range = new vscode.Range(
              new vscode.Position(block.start, 0),
              document.lineAt(document.lineCount - 1).range.end
            );
          }
        }

        return roots;
      }
    }
  );

  context.subscriptions.push(provider);
}

function activateReferences(context) {
  const provider = vscode.languages.registerReferenceProvider(
    { language: "mslc" },
    {
      async provideReferences(document, position, referenceContext) {
        const wordRange = document.getWordRangeAtPosition(
          position,
          /[A-Za-z_]\w*/
        );

        if (!wordRange) return [];

        const name = document.getText(wordRange);
        const escaped = name.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");
        const pattern = new RegExp("\\b" + escaped + "\\b", "g");

        const results = [];
        const seen = new Set();
        const files = await vscode.workspace.findFiles(
          "**/*.mslc",
          "**/{node_modules,.git}/**"
        );

        const uris = new Map();
        for (const uri of files) uris.set(uri.toString(), uri);
        uris.set(document.uri.toString(), document.uri);

        for (const uri of uris.values()) {
          let target;

          try {
            target = uri.toString() === document.uri.toString()
              ? document
              : await vscode.workspace.openTextDocument(uri);
          } catch {
            continue;
          }

          const text = target.getText();
          const lines = text.split(/\r?\n/);

          for (let lineNumber = 0; lineNumber < lines.length; lineNumber++) {
            const line = lines[lineNumber];

            if (line.trimStart().startsWith("#")) continue;

            pattern.lastIndex = 0;
            let match;

            while ((match = pattern.exec(line)) !== null) {
              const start = new vscode.Position(lineNumber, match.index);
              const end = new vscode.Position(
                lineNumber, match.index + match[0].length
              );
              const key = uri.toString() + ":" + lineNumber + ":" + match.index;

              if (seen.has(key)) continue;
              seen.add(key);

              results.push(new vscode.Location(uri, new vscode.Range(start, end)));
            }
          }
        }

        return results;
      }
    }
  );

  context.subscriptions.push(provider);
}



async function findModuleSourceUri(document, moduleName) {
  const relative = moduleName.replace(/\./g, path.sep) + ".mslc";
  const folders = vscode.workspace.workspaceFolders || [];
  const candidates = [
    path.resolve(path.dirname(document.uri.fsPath), relative),
    ...folders.map(folder => path.resolve(folder.uri.fsPath, relative)),
    ...folders.map(folder => path.resolve(folder.uri.fsPath, "Lib", relative))
  ];

  for (const filename of [...new Set(candidates)]) {
    try {
      await vscode.workspace.fs.stat(vscode.Uri.file(filename));
      return vscode.Uri.file(filename);
    } catch (_) {}
  }

  return null;
}

function findSymbolDeclaration(document, symbolName) {
  const escaped = symbolName.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");
  const patterns = [
    new RegExp("^\\s*(?:export\\s+)?create\\s+(?:a|an)\\s+class\\s+called\\s+" + escaped + "\\b", "i"),
    new RegExp("^\\s*(?:export\\s+)?create\\s+(?:a|an)\\s+function\\s+called\\s+" + escaped + "\\b", "i"),
    new RegExp("^\\s*(?:export\\s+)?remember\\s+.*\\b" + escaped + "\\b.*\\s+as\\b", "i"),
    new RegExp("^\\s*action\\s+" + escaped + "\\b", "i"),
    new RegExp("^\\s*constructor\\s*$", "i")
  ];

  for (let i = 0; i < document.lineCount; i++) {
    const line = document.lineAt(i).text;
    if (patterns.some(pattern => pattern.test(line))) {
      const start = line.search(/[A-Za-z_]\w*/);
      const nameIndex = line.indexOf(symbolName, Math.max(0, start));

      if (nameIndex >= 0) {
        return new vscode.Location(
          document.uri,
          new vscode.Range(
            new vscode.Position(i, nameIndex),
            new vscode.Position(i, nameIndex + symbolName.length)
          )
        );
      }
    }
  }

  return null;
}

function activateDefinitions(context) {
  const provider = vscode.languages.registerDefinitionProvider(
    { language: "mslc" },
    {
      async provideDefinition(document, position) {
        const wordRange = document.getWordRangeAtPosition(
          position,
          /[A-Za-z_]\w*/
        );

        if (!wordRange) return null;

        const name = document.getText(wordRange);
        const line = document.lineAt(position.line).text;

        // First, handle a symbol imported from another module.
        const importPattern =
          /^\s*from\s+([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)*)\s+import\s+(.+?)\s*$/;

        const imports = [];
        for (let i = 0; i < document.lineCount; i++) {
          const importLine = document.lineAt(i).text;
          const match = importLine.match(importPattern);
          if (!match) continue;

          const moduleName = match[1];
          const entries = match[2].split(",");

          for (const entry of entries) {
            const item = entry.trim().match(
              /^([A-Za-z_]\w*|\*)\s*(?:as\s+([A-Za-z_]\w*))?$/
            );
            if (!item || item[1] === "*") continue;

            imports.push({
              moduleName,
              originalName: item[1],
              alias: item[2] || item[1],
              lineNumber: i
            });
          }
        }

        // Cmd/Ctrl+Click on an imported name or its alias.
        const matchingImport = imports.find(item =>
          item.lineNumber === position.line &&
          (item.originalName === name || item.alias === name)
        );

        // Cmd/Ctrl+Click on a use of an imported name.
        const imported = matchingImport ||
          imports.find(item => item.alias === name);

        if (imported) {
          const uri = await findModuleSourceUri(
            document,
            imported.moduleName
          );

          if (uri) {
            try {
              const target = await vscode.workspace.openTextDocument(uri);
              const location = findSymbolDeclaration(
                target,
                imported.originalName
              );
              if (location) return location;
            } catch (_) {}
          }
        }

        // Otherwise, look for a declaration in the current file.
        return findSymbolDeclaration(document, name);
      }
    }
  );

  context.subscriptions.push(provider);
}

function activate(context) {
  const provider = vscode.languages.registerCompletionItemProvider(
    { language: "mslc", scheme: "file" },
    {
      async provideCompletionItems(document, position) {
        const items = [];
        const data = scan(document, position);
        const imported = await getImportedSymbols(document);

        const linePrefix = document.lineAt(position.line).text.slice(0, position.character);

        const moduleContext = linePrefix.match(/^\s*from\s+([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)*)?$/);

        if (moduleContext) {
          const typed = moduleContext[1] || "";
          const start = linePrefix.indexOf("from") + 5;
          const range = new vscode.Range(position.line, start, position.line, position.character);
          const modules = await findWorkspaceModules();

          for (const name of modules) {
            if (!name.toLowerCase().startsWith(typed.toLowerCase())) continue;

            const item = new vscode.CompletionItem(name, vscode.CompletionItemKind.Module);
            item.insertText = name;
            item.range = range;
            item.detail = "MSLC module";
            items.push(item);
          }

          return items;
        }

        const importContext = linePrefix.match(
          /^\s*from\s+([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)*)\s+import\s+(?:[A-Za-z_]\w*\s*,\s*)*([A-Za-z_]\w*)?$/
        );

        if (importContext) {
          const moduleName = importContext[1];
          const typed = importContext[2] || "";
          const start = position.character - typed.length;
          const range = new vscode.Range(position.line, start, position.line, position.character);
          const module = await findModuleForCompletion(document, moduleName);

          if (module) {
            for (const name of [...module.functions.keys(), ...module.classes.keys(), ...module.variables.keys()]) {
              if (!name.toLowerCase().startsWith(typed.toLowerCase())) continue;

              const isClass = module.classes.has(name);
              const isVariable = module.variables.has(name);
              const kind = isClass
                ? vscode.CompletionItemKind.Class
                : isVariable
                  ? vscode.CompletionItemKind.Variable
                  : vscode.CompletionItemKind.Function;
              const item = new vscode.CompletionItem(name, kind);
              item.insertText = name;
              item.range = range;
              item.detail = isClass ? "Exported class" : isVariable ? "Exported variable" : "Exported function";
              items.push(item);
            }
          }

          return items;
        }

        const line = document.lineAt(position).text;
        const prefix = line.slice(0, position.character);
        const trimmed = prefix.trimStart();
        const scope = data.activeScope;

        const addVariable = (name, description, scopeLabel) => {
          add(
            items,
            name,
            vscode.CompletionItemKind.Variable,
            scopeLabel + " · " + description,
            doc(description, "Available in this scope."),
            "0-" + name
          );
        };

        const addFunction = (name, params, description, sortPrefix) => {
          add(
            items,
            name,
            vscode.CompletionItemKind.Function,
            description + " · " + name + "(" + params.join(", ") + ")",
            doc(description, "Usage: `call " + name +
              (params.length ? " with " + params.join(", ") : "") + "`"),
            sortPrefix + "-" + name
          );
        };

        const addClass = (name, importedInfo = null) => {
          const actions = importedInfo ? importedInfo.actions : (data.classes.get(name) || []);
          add(
            items,
            name,
            vscode.CompletionItemKind.Class,
            "Class · " + actions.length + " action(s)",
            doc("User-defined class", "Use after `create an object from`."),
            "0-" + name
          );
        };


        const objectContext = prefix.match(/\btell\s+([A-Za-z_]\w*)?$/);
        if (objectContext) {
          const visibleObjects = new Map();

          for (const [name, className] of data.objects) {
            visibleObjects.set(name, className);
          }

          if (scope) {
            for (const [name, className] of scope.objects) {
              visibleObjects.set(name, className);
            }
          }

          for (const [name, className] of visibleObjects) {
            add(
              items,
              name,
              vscode.CompletionItemKind.Variable,
              "Object instance · " + className,
              doc(
                "Instance of class `" + className + "`",
                "Use `tell " + name + " to ActionName` to call one of its actions."
              ),
              "0-" + name
            );
          }

          return items;
        }

        const methodContext = prefix.match(/\btell\s+([A-Za-z_]\w*)\s+to(?:\s+([A-Za-z_]\w*))?$/);
        if (methodContext) {
          const objectName = methodContext[1];
          const className =
            (scope && scope.objects.get(objectName)) ||
            data.objects.get(objectName);

          const actions = className
            ? (data.classes.get(className) || imported.classes.get(className)?.actions || [])
            : [];
          for (const action of actions) {
            add(
              items,
              action.name,
              vscode.CompletionItemKind.Method,
              "Action · " + className + " · " + action.name +
                "(" + action.params.join(", ") + ")",
              doc(
                "Action of class `" + className + "`",
                "Usage: `tell " + objectName + " to " + action.name +
                  (action.params.length ? " with " + action.params.join(", ") : "") + "`"
              ),
              "0-" + action.name
            );
          }
          return items;
        }

        if (/\bcreate\s+(?:a|an)\s+object\s+from\s+[A-Za-z_]\w*$/.test(prefix)) {
          for (const name of data.classes.keys()) addClass(name);
          for (const [name, info] of imported.classes) addClass(name, info);
          return items;
        }

        if (/\bcall\s+[A-Za-z_]*$/.test(prefix)) {
          for (const [name, signature, description] of BUILTINS) {
            const params = signature.slice(name.length + 1, -1).split(", ").filter(Boolean);
            addFunction(name, params, "Built-in · " + description, "0");
          }

          for (const [name, params] of data.functions) {
            addFunction(name, params, "User-defined function", "1");
          }
          for (const [name, params] of imported.functions) {
            if (!data.functions.has(name)) {
              addFunction(name, params, "Imported function", "1");
            }
          }
          return items;
        }

        if (/\b(?:set\s+)?self's\s+[A-Za-z_]*$/.test(prefix)) {
          const className = scope && scope.className;
          const names = className ? data.properties.get(className) || new Set() : new Set();

          for (const name of names) {
            add(
              items,
              name,
              vscode.CompletionItemKind.Field,
              "Property · " + className,
              doc("Class property", "Property assigned to instances of `" + className + "`."),
              "0-" + name
            );
          }
          return items;
        }

        if (/^\s*(?:export\s+)?create\s+(?:a|an)\s+class\s+called\s+[A-Za-z_]*$/.test(prefix) ||
            /^\s*(?:export\s+)?create\s+(?:a|an)\s+function\s+called\s+[A-Za-z_]*$/.test(prefix) ||
            /^\s*action\s+[A-Za-z_]*$/.test(prefix) ||
            /^\s*remember\s+[A-Za-z_]*$/.test(prefix) ||
            /^\s*receive\s+[A-Za-z_]*$/.test(prefix)) {
          return items;
        }

        const expressionContext =
          /^\s*(?:show|return)\b/.test(prefix) ||
          /\b(?:as|with)\s*$/.test(prefix) ||
          /^\s*$/.test(prefix) ||
          /\b(?:show|return|as|with)\s+[^#]*$/.test(prefix);

        if (!expressionContext) {
          for (const [name, description] of KEYWORDS) {
            const item = new vscode.CompletionItem(
              name,
              vscode.CompletionItemKind.Keyword
            );
            item.insertText = name;
            item.detail = "MSLC keyword";
            item.documentation = doc("MSLC keyword: " + name, description);
            item.sortText = "2-" + name.toLowerCase();
            items.push(item);
          }
          return items;
        }

        const visibleNames = new Set();

        if (scope && scope.className) {
          addVariable(
            "self",
            "Current instance of " + scope.className,
            "Implicit receiver"
          );
          visibleNames.add("self");
        }

        if (scope) {
          for (const [name, description] of scope.variables) {
            addVariable(name, description, "Current scope");
            visibleNames.add(name);
          }
        }

        for (const [name, description] of data.variables) {
          if (!visibleNames.has(name)) {
            addVariable(name, description, "Global scope");
            visibleNames.add(name);
          }
        }

        for (const [name, description] of imported.variables) {
          if (!visibleNames.has(name)) {
            addVariable(name, description, "Imported module");
          }
        }

        return items;
      }
    },
    ..."abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_ '".split("")
  );

  context.subscriptions.push(provider);
  activateFolding(context);
  activateDocumentSymbols(context);
  activateReferences(context);
  activateDefinitions(context);

  activateInlayHints(context);
  activateHover(context);
  activateDiagnostics(context);
  activateDiagnosticHover(context);
  activateDiagnosticCodeActions(context);
}

function deactivate() {}

module.exports = { activate, deactivate };
