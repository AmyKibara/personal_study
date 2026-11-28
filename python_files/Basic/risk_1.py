#risk register is a structured list that could negatively affect a system or operation, prioritizing and measuring them including how they'd be controlled. (preventive fault management); its anatomy: id, description, cause, impact, likelihood(1-5), severity(1-5), risk score, mitigation, owner, status(open, mitigated, closed). Risk scrore = likelihood x severity, higher scores for higher priorities
#a large language model is a probabilistic sequence model trained on massive text corpora that can infer patterns, generate structured text, and reason approximately over language, it can read descriptions, propose risks, estimate likelihood and severity and suggest mitigations

#risk as a data object
from dataclasses import dataclass
@dataclass
class Risk:
    risk_id: str
    description: str
    likelihood: int #probability, float
    severity: int #severity
    mitigation: str
    owner : str
    status: str = "Open"
    @property
    def score(self):
        return self.likelihood * self.severity
    #risk register container
class RiskRegister:
    def __init__(self):
        self.risks = []
    def add_risk(self, risk: Risk):
        self.risks.append(risk)
    def high_risks(self, threshold=12):
        return [r for r in self.risks if r.score >= threshold]
    def sort_by_score(self):
        return sorted(self.risks, key=lambda r:r.score, reverse=True)
    def summary(self):
        return{
            "total_risks": len(self.risks),
            "open_risks":sum(r.status == "Open" for r in self.risks),
            "max_risk_score": max((r.score for r in self.risks), default=0)
        }
register = RiskRegister()
register.add_risk(
    Risk("r1", "some_random_err", likelihood=4, severity=5, mitigation="open the door", owner="Steve")
)
register.add_risk(
    Risk("r2", "some_random_err2", likelihood=1, severity=5, mitigation="close the door", owner="Rachel")
)
for risk in register.sort_by_score():
    print(risk.risk_id, risk.score, risk.description)
import unittest
class TestRiskRegister(unittest.TestCase):
    def test_risk_score(self):
        risk = Risk("r3", "test", 3,4,"None", "meh")
        self.assertEqual(risk.score, 12)
    def test_high_risk_filter(self):
        register = RiskRegister()
        register.add_risk(Risk("r4", "high", 5, 5, "drink", "kit"))
        register.add_risk(Risk("r5", "high", 1,2, "sleep", "ALicia"))
        high_risks = register.high_risks(threshold=10)
        self.assertEqual(len(high_risks), 1)
if __name__ == "__main__":
    unittest.main()