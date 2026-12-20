// Runs when the user clicks "Predict"
const form = document.getElementById("loanForm");

form.addEventListener("submit", async function (event) {
  event.preventDefault(); // stop the page from reloading

  // 1. Collect values from the form
  const data = new URLSearchParams({
    income: document.getElementById("income").value,
    loan: document.getElementById("loan").value,
    months: document.getElementById("months").value,
    credit: document.getElementById("credit").value,
    years: document.getElementById("years").value,
    existingEmi: document.getElementById("existingEmi").value,
  });

  try {
    // 2. Send them to the C++ backend
    const response = await fetch("/predict", { method: "POST", body: data });
    const result = await response.json();

    if (!response.ok) {
      alert(result.error || "Something went wrong");
      return;
    }

    // 3. Show the result on the page
    showResult(result);
  } catch (error) {
    alert("Could not reach the server. Is the C++ backend running?");
  }
});

function showResult(r) {
  const verdict = document.getElementById("verdict");
  verdict.textContent = r.approved ? "✅ Likely to be APPROVED" : "❌ Likely to be REJECTED";
  verdict.className = r.approved ? "approved" : "rejected";

  document.getElementById("probText").textContent = "Approval probability: " + r.probability + "%";
  document.getElementById("barFill").style.width = r.probability + "%";
  document.getElementById("barFill").style.background = r.approved ? "#1b8a3a" : "#c0392b";

  document.getElementById("emiText").textContent = "₹" + r.emi;
  document.getElementById("dtiText").textContent = r.dti + "%";

  const list = document.getElementById("reasons");
  list.innerHTML = "";
  r.reasons.forEach(function (text) {
    const li = document.createElement("li");
    li.textContent = text;
    list.appendChild(li);
  });

  document.getElementById("result").classList.remove("hidden");
  document.getElementById("result").scrollIntoView({ behavior: "smooth" });
}
