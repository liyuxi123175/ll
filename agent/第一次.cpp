"""
多 Agent 协作智能文档审核系统示例
----------------------------------------------------
项目目标：
1. 核心痛点：
- 企业或科研文档审核耗时长，容易漏检语法、逻辑或合规问题
- 人工审核成本高且存在主观偏差
- 多类型审核需求难以单 Agent 完成
2. 核心逻辑流：
- 文档加载
- 多 Agent 协作：
* GrammarAgent 语法检查
* LogicAgent 逻辑审查
* ComplianceAgent 合规审查
- 长链推理 / 多 Agent 协作：
* 每个 Agent 输出问题及分析
* ReviewSystem 聚合所有 Agent 结果
* 可进一步触发改进建议或二轮推理
----------------------------------------------------
"""

from typing import List, Dict
import docx
import re

# ----------------------------
# Agent 基类
# ----------------------------
class Agent :
    """
    所有审核 Agent 的基类
    核心逻辑：
    - 输入文本
    - 输出问题列表与摘要
    """
    def __init__(self, name: str) :
    self.name = name

    def review(self, text: str)->Dict :
    raise NotImplementedError("子类需实现 review 方法")

# ----------------------------
    # 语法检查 Agent
# ----------------------------
    class GrammarAgent(Agent) :
    def review(self, text: str)->Dict :
    issues = []
    sentences = re.split(r'[.!?]', text)
    for idx, sentence in enumerate(sentences, 1) :
        if sentence and sentence[0].islower() :
            issues.append(f"句子 {idx} 首字母应大写")
            return { "agent": self.name, "issues" : issues, "summary" : f"发现 {len(issues)} 处语法问题" }

# ----------------------------
            # 逻辑审查 Agent
# ----------------------------
            class LogicAgent(Agent) :
            def review(self, text: str)->Dict :
            issues = []
            # 简单规则示例，长链推理可升级为 GPT 或规则链
            if "因此" in text and "如果" not in text :
issues.append("出现 '因此' 但缺少因果条件")
return { "agent": self.name, "issues" : issues, "summary" : f"发现 {len(issues)} 处逻辑问题" }

# ----------------------------
# 合规性审查 Agent
# ----------------------------
class ComplianceAgent(Agent) :
    def review(self, text: str)->Dict :
    issues = []
    prohibited_terms = ["机密", "内部使用"]
    for term in prohibited_terms :
if term in text :
issues.append(f"包含敏感词：{term}")
return { "agent": self.name, "issues" : issues, "summary" : f"发现 {len(issues)} 处合规问题" }

# ----------------------------
# 文档加载器
# ----------------------------
def load_document(file_path: str)->str:
if file_path.endswith(".txt") :
    with open(file_path, "r", encoding = "utf-8") as f :
return f.read()
elif file_path.endswith(".docx") :
    doc = docx.Document(file_path)
    return "\n".join([para.text for para in doc.paragraphs])
else:
raise ValueError("仅支持 .txt 和 .docx 文件")

# ----------------------------
# 多 Agent 协作审核系统
# ----------------------------
class DocumentReviewSystem :
    """
    核心逻辑流：
    1. 遍历所有 Agent 执行 review
    2. 聚合所有问题
    3. 输出总问题数及详细列表
    可扩展：
    - 二轮推理：对初步问题进行改进建议
    - 动态调整 Agent 协作顺序，实现长链推理
    """
    def __init__(self, agents: List[Agent]) :
    self.agents = agents

    def review_document(self, text: str)->Dict :
    results = []
    for agent in self.agents :
        result = agent.review(text)
        results.append(result)
        summary = {
            "total_issues": sum(len(r["issues"]) for r in results),
            "details" : results
    }
        return summary

# ----------------------------
        # 主程序示例
# ----------------------------
        if __name__ == "__main__":
# 初始化 Agents（多 Agent 协作）
agents = [
    GrammarAgent("语法检查 Agent"),
        LogicAgent("逻辑审查 Agent"),
        ComplianceAgent("合规审查 Agent")
]

# 初始化系统
review_system = DocumentReviewSystem(agents)

# 加载文档
file_path = "example.txt"  # 替换为你的文档路径
text = load_document(file_path)

# 执行多 Agent 协作审核
result = review_system.review_document(text)

# 输出结果
print(f"总问题数: {result['total_issues']}")
for detail in result['details']:
print(f"\nAgent: {detail['agent']}")
print(f"摘要: {detail['summary']}")
if detail['issues'] :
    print("问题列表:")
    for issue in detail['issues'] :
        print(f" - {issue}")