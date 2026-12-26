#!/usr/bin/env node

const fs = require("node:fs");
const path = require("node:path");

const ROOT = path.resolve(__dirname, "..");
const OUTPUT_DIR = "docs/generated/mslc";
const README_FILES = [
  { path: "README.md", prefix: "main" },
  { path: "Interpreter/readme.md", prefix: "interpreter" },
  { path: "VSExtension/README.md", prefix: "vsextension" }
];

const KEYWORDS = new Set([
  "a", "an", "and", "as", "ask", "break", "call", "called", "class",
  "continue", "create", "do", "divide", "end", "export", "false",
  "from", "function", "greater", "if", "import", "is", "joined", "less",
  "minus", "modulo", "multiply", "not", "object", "or", "otherwise",
  "plus", "receive", "remember", "repeat", "return", "set", "show", "than",
  "then", "times", "to", "true", "tell", "while", "with", "constructor",
  "action"
]);

const BUILT_INS = new Set([
  "sqrt", "pow", "abs", "round", "floor", "ceil", "min", "max", "log10",
  "ln", "exp", "sin", "cos", "tan", "asin", "acos", "atan", "degrees",
  "radians", "sign", "is_even", "is_odd", "gcd", "lcm", "is_prime",
  "factorial", "is_perfect", "sum_of_digits", "reverse_number",
  "is_palindrome", "count_digits", "is_armstrong", "fibonacci", "gcd_list",
  "lcm_list", "is_power_of_two", "is_power_of_three", "is_power_of_five",
  "is_power_of", "is_perfect_square", "is_perfect_cube", "is_power_of_ten",
  "is_power_of_six", "is_power_of_seven", "is_power_of_eight",
  "is_power_of_nine", "is_power_of_base", "isqrt", "icbrt", "is_triangular",
  "is_fibonacci"
]);

const COLORS = {
  background: "#0d1117",
  header: "#161b22",
  foreground: "#c9d1d9",
  keyword: "#ff7b72",
  name: "#d2a8ff",
  identifier: "#79c0ff",
  string: "#a5d6ff",
  number: "#79c0ff",
  operator: "#ffa657",
  comment: "#8b949e",
  lineNumber: "#6e7681"
};

const WRAPPED_BLOCK =
  /<!-- mslc-svg:start -->\r?\n!\[MSLC syntax-highlighted example\]\([^)]+\)\r?\n\r?\n<details>\r?\n<summary>View\/copy source<\/summary>\r?\n\r?\n```mslc\r?\n([\s\S]*?)\r?\n```\r?\n\r?\n<\/details>\r?\n<!-- mslc-svg:end -->/g;
const SOURCE_BLOCK = /^(`{3,})mslc[ \t]*\r?\n([\s\S]*?)^\1[ \t]*$/gm;

function escapeXml(text) {
  return text.replace(/[&<>"']/g, (character) => ({
    "&": "&amp;",
    "<": "&lt;",
    ">": "&gt;",
    '"': "&quot;",
    "'": "&apos;"
  })[character]);
}

function tokenColor(word, previousWord) {
  const normalized = word.toLowerCase();
  if (KEYWORDS.has(normalized)) return COLORS.keyword;
  if (BUILT_INS.has(normalized)) return COLORS.name;
  if (["called", "action", "to", "from", "call", "tell"].includes(previousWord)) {
    return COLORS.name;
  }
  return COLORS.identifier;
}

function renderLine(line) {
  let output = "";
  let index = 0;
  let previousWord = "";

  while (index < line.length) {
    const rest = line.slice(index);

    if (line[index] === "#") {
      output += `<tspan fill="${COLORS.comment}">${escapeXml(rest)}</tspan>`;
      break;
    }

    const stringMatch = rest.match(/^"(?:\\.|[^"\\])*"/);
    if (stringMatch) {
      output += `<tspan fill="${COLORS.string}">${escapeXml(stringMatch[0])}</tspan>`;
      index += stringMatch[0].length;
      previousWord = "";
      continue;
    }

    const wordMatch = rest.match(/^[A-Za-z_][A-Za-z0-9_]*/);
    if (wordMatch) {
      const word = wordMatch[0];
      const color = tokenColor(word, previousWord);
      output += `<tspan fill="${color}">${escapeXml(word)}</tspan>`;
      previousWord = word.toLowerCase();
      index += word.length;
      continue;
    }

    const numberMatch = rest.match(/^\d+(?:\.\d+)?/);
    if (numberMatch) {
      output += `<tspan fill="${COLORS.number}">${numberMatch[0]}</tspan>`;
      index += numberMatch[0].length;
      previousWord = "";
      continue;
    }

    const operatorMatch = rest.match(/^(?:==|!=|>=|<=|[+\-*\/%^=<>])/);
    if (operatorMatch) {
      output += `<tspan fill="${COLORS.operator}">${escapeXml(operatorMatch[0])}</tspan>`;
      index += operatorMatch[0].length;
      previousWord = "";
      continue;
    }

    const character = line[index];
    if (character === "@") {
      output += `<tspan fill="${COLORS.name}">@</tspan>`;
    } else {
      output += escapeXml(character);
    }
    if (!/\s/.test(character)) previousWord = "";
    index++;
  }

  return output;
}

function renderSvg(source, title) {
  const lines = source.replace(/\r\n/g, "\n").replace(/\n$/, "").split("\n");
  const longestLine = Math.max(0, ...lines.map((line) => [...line].length));
  const width = Math.max(760, Math.ceil(longestLine * 9.5 + 112));
  const height = 78 + lines.length * 28;
  const codeLines = lines.map((line, index) => {
    const y = 82 + index * 28;
    return [
      `<text x="54" y="${y}" fill="${COLORS.lineNumber}" text-anchor="end">${index + 1}</text>`,
      `<text x="76" y="${y}" fill="${COLORS.foreground}">${renderLine(line)}</text>`
    ].join("\n");
  }).join("\n");
  const safeTitle = escapeXml(title);
  const description = escapeXml(`${lines.length} lines of MSLC source with keyword, string, number, operator, and comment colors.`);

  return `<svg xmlns="http://www.w3.org/2000/svg" width="${width}" height="${height}" viewBox="0 0 ${width} ${height}" role="img" aria-labelledby="title description">
  <title id="title">${safeTitle}</title>
  <desc id="description">${description}</desc>
  <rect width="${width}" height="${height}" rx="12" fill="${COLORS.background}"/>
  <path d="M12 0h${width - 24}a12 12 0 0 1 12 12v40H0V12A12 12 0 0 1 12 0Z" fill="${COLORS.header}"/>
  <circle cx="24" cy="26" r="6" fill="#ff5f57"/>
  <circle cx="44" cy="26" r="6" fill="#febc2e"/>
  <circle cx="64" cy="26" r="6" fill="#28c840"/>
  <text x="${width / 2}" y="31" fill="${COLORS.foreground}" font-family="ui-monospace, SFMono-Regular, Menlo, Consolas, monospace" font-size="13" text-anchor="middle">${safeTitle}</text>
  <g font-family="ui-monospace, SFMono-Regular, Menlo, Consolas, monospace" font-size="15">
${codeLines}
  </g>
</svg>
`;
}

function makeMarkdownBlock(imagePath, source) {
  const copyableSource = source.replace(/\r?\n$/, "");
  return [
    "<!-- mslc-svg:start -->",
    `![MSLC syntax-highlighted example](${imagePath})`,
    "",
    "<details>",
    "<summary>View/copy source</summary>",
    "",
    "```mslc",
    copyableSource,
    "```",
    "",
    "</details>",
    "<!-- mslc-svg:end -->"
  ].join("\n");
}

function main() {
  const outputDirectory = path.join(ROOT, OUTPUT_DIR);
  fs.mkdirSync(outputDirectory, { recursive: true });

  for (const entry of fs.readdirSync(outputDirectory, { withFileTypes: true })) {
    if (entry.isFile() && /^(main|interpreter|vsextension)-\d{3}\.svg$/.test(entry.name)) {
      fs.unlinkSync(path.join(outputDirectory, entry.name));
    }
  }

  for (const readme of README_FILES) {
    const markdownPath = path.join(ROOT, readme.path);
    const markdown = fs.readFileSync(markdownPath, "utf8");
    const originalMarkdown = markdown.replace(WRAPPED_BLOCK, (_match, source) =>
      `\`\`\`mslc\n${source}\n\`\`\``
    );
    let sampleIndex = 0;

    const updatedMarkdown = originalMarkdown.replace(SOURCE_BLOCK, (_match, _fence, source) => {
      sampleIndex++;
      const fileName = `${readme.prefix}-${String(sampleIndex).padStart(3, "0")}.svg`;
      const outputPath = path.join(outputDirectory, fileName);
      const imagePath = path.posix.relative(
        path.posix.dirname(readme.path),
        path.posix.join(OUTPUT_DIR, fileName)
      );
      const title = `${readme.path} · MSLC example ${sampleIndex}`;

      fs.writeFileSync(outputPath, renderSvg(source, title));
      return makeMarkdownBlock(imagePath, source);
    });

    if (sampleIndex === 0) {
      throw new Error(`No fenced mslc blocks found in ${readme.path}`);
    }

    fs.writeFileSync(markdownPath, updatedMarkdown);
    console.log(`Rendered ${sampleIndex} MSLC blocks from ${readme.path}`);
  }
}

main();
