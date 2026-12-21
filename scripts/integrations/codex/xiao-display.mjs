import { execFileSync } from "node:child_process";
import { setTimeout as wait } from "node:timers/promises";
import { fileURLToPath } from "node:url";

const cli = fileURLToPath(new URL("../../../packages/tiny-engineer-cli/bin/tiny-engineer.js", import.meta.url));
const [action] = process.argv.slice(2);
const directStates = new Set(["thinking", "reading", "typing", "waiting", "none", "sleep"]);

function display(state) {
  execFileSync(process.execPath, [cli, "anim", state, "--transport", "serial"], {
    stdio: "ignore",
    timeout: 1800,
  });
}

function toolFailed(response) {
  const exitCode = response?.exit_code ?? response?.exitCode;
  const reportedExit = typeof response === "string"
    ? response.match(/^Process exited with code (-?\d+)\b/m)
    : null;
  return response?.isError === true ||
    (typeof exitCode === "number" && exitCode !== 0) ||
    (reportedExit !== null && Number(reportedExit[1]) !== 0);
}

try {
  if (directStates.has(action)) {
    display(action);
  } else if (action === "stop" || action === "tool-result") {
    let input = "";
    for await (const chunk of process.stdin) input += chunk;
    const event = JSON.parse(input);
    if (action === "stop") {
      if (typeof event.last_assistant_message === "string" && event.last_assistant_message.trim()) {
        display("talking");
        await wait(1200);
      }
      display("ring");
    } else if (toolFailed(event.tool_response)) {
      display("error");
    }
  }
} catch {
  // A disconnected display must not interrupt the Codex session.
}

if (action === "stop") console.log("{}");
